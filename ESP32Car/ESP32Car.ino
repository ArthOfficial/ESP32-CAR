/* ESP32-WROOM-32 / L298N / TFmini-S / NEO-6M
 * Arduino-ESP32 3.x; libraries: TinyGPSPlus, WebSockets, ArduinoJson 7.
 * Open this sketch with Control.h and Dashboard.h in the same folder.
 */
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>
#include <ArduinoJson.h>
#include <TinyGPS++.h>
#include <esp_system.h>
#include "Control.h"
#include "Dashboard.h"

const char *AP_SSID = "ESP32-Rover";
const char *AP_PASSWORD = "rover-drive-32"; // Change before use; at least 8 characters.
constexpr int ENA = 25, IN1 = 26, IN2 = 27, IN3 = 14, IN4 = 32, ENB = 33;
constexpr int LIDAR_RX = 18, GPS_RX = 16;
constexpr int PWM_HZ = 15000;

WebServer http(80);
WebSocketsServer ws(81);
HardwareSerial lidarUart(1), gpsUart(2);
TinyGPSPlus gps;
TinyGPSCustom rmcStatus(gps, "GPRMC", 2), gnRmcStatus(gps, "GNRMC", 2);
TinyGPSCustom ggaQuality(gps, "GPGGA", 6), gnGgaQuality(gps, "GNGGA", 6);
TFmini tfmini;
Car car;
SemaphoreHandle_t stateMutex;

struct Point { double lat = 0, lng = 0; bool set = false; } home, destination, navTarget;
struct GPSStats {
  uint32_t chars = 0, passed = 0, failed = 0, fixAge = UINT32_MAX;
  uint32_t byteAt = 0, nmeaAt = 0, rmcAt = 0, ggaAt = 0;
  bool locationValid = false, rmcOK = false, ggaOK = false;
  bool satellitesValid = false, hdopValid = false, speedValid = false;
  double lat = 0, lng = 0, hdop = 99, speed = 0, course = 0;
  int satellites = 0;
  const char *warning = "NO GPS UART DATA";
} gpsStats;
int owner = -1;
uint32_t clientToken[WEBSOCKETS_SERVER_CLIENT_MAX] = {};
uint32_t clientSequence[WEBSOCKETS_SERVER_CLIENT_MAX] = {};
bool pwmReady = false;

void lockState() { xSemaphoreTake(stateMutex, portMAX_DELAY); }
void unlockState() { xSemaphoreGive(stateMutex); }

// Zero output uses dynamic braking. Remove the L298N ENA/ENB jumpers.
void motor(int enable, int a, int b, int requested, int &previous) {
  requested = bounded(requested, -255, 255);
  if (requested == previous) return;
  ledcWrite(enable, 0);
  digitalWrite(a, requested > 0 ? HIGH : LOW);
  digitalWrite(b, requested < 0 ? HIGH : LOW);
  // A brief disabled interval before a direction change avoids a hard reversal edge.
  if ((previous > 0 && requested < 0) || (previous < 0 && requested > 0)) delayMicroseconds(80);
  ledcWrite(enable, requested == 0 ? 255 : abs(requested));
  previous = requested;
}

void gpsFixField(TinyGPSCustom &field, bool &valid, uint32_t &at, bool rmc, uint32_t now) {
  if (!field.isUpdated()) return;
  const char *s = field.value();
  valid = rmc ? s[0] == 'A' : s[0] >= '1' && s[0] <= '8';
  at = now;
}

void readSensors(uint32_t now) {
  // Bounded drains keep the motor task responsive even on a noisy UART.
  for (int n = 0; n < 256 && lidarUart.available(); ++n) {
    tfmini.feed(lidarUart.read(), now);
    car.observeLidar(tfmini.reading); // Count every frame, including bad/intervening near returns.
  }
  for (int n = 0; n < 256 && gpsUart.available(); ++n) {
    gps.encode(gpsUart.read()); gpsStats.byteAt = now;
    // Inspect each committed sentence, including an explicit invalid fix.
    gpsFixField(rmcStatus, gpsStats.rmcOK, gpsStats.rmcAt, true, now);
    gpsFixField(gnRmcStatus, gpsStats.rmcOK, gpsStats.rmcAt, true, now);
    gpsFixField(ggaQuality, gpsStats.ggaOK, gpsStats.ggaAt, false, now);
    gpsFixField(gnGgaQuality, gpsStats.ggaOK, gpsStats.ggaAt, false, now);
  }
  gpsStats.chars = gps.charsProcessed();
  if (gpsStats.passed != gps.passedChecksum()) gpsStats.nmeaAt = now;
  gpsStats.passed = gps.passedChecksum(); gpsStats.failed = gps.failedChecksum();
  gpsStats.locationValid = gps.location.isValid(); gpsStats.fixAge = gps.location.age();
  gpsStats.lat = gps.location.lat(); gpsStats.lng = gps.location.lng();
  gpsStats.satellites = gps.satellites.isValid() ? gps.satellites.value() : 0;
  gpsStats.hdop = gps.hdop.isValid() ? gps.hdop.hdop() : 99;
  gpsStats.speed = gps.speed.isValid() ? gps.speed.kmph() : 0;
  gpsStats.course = gps.course.isValid() ? gps.course.deg() : 0;
  gpsStats.satellitesValid = gps.satellites.isValid() && gps.satellites.age() < 3000;
  gpsStats.hdopValid = gps.hdop.isValid() && gps.hdop.age() < 3000;
  gpsStats.speedValid = gps.speed.isValid() && gps.speed.age() < 1500 && gpsStats.rmcOK;
  const char *why = "GPS READY";
  if (!gpsStats.chars || age(now, gpsStats.byteAt) >= 3000) why = "NO GPS UART DATA";
  else if (!gpsStats.passed || age(now, gpsStats.nmeaAt) >= 3000) why = "GPS BYTES RECEIVED BUT NO VALID NMEA";
  else if (!gpsStats.locationValid || !gpsStats.rmcOK || !gpsStats.ggaOK) why = "WAITING FOR GPS FIX";
  else if (gpsStats.fixAge >= 3000 || age(now, gpsStats.rmcAt) >= 3000 || age(now, gpsStats.ggaAt) >= 3000 ||
           gps.satellites.age() >= 3000 || gps.hdop.age() >= 3000) why = "GPS FIX STALE";
  else if (gpsStats.satellites < 4) why = "NOT ENOUGH SATELLITES";
  else if (gpsStats.hdop > 2.5) why = "GPS SIGNAL WEAK";
  gpsStats.warning = why;
  car.gps.ready = strcmp(why, "GPS READY") == 0;
  if (car.gps.ready) car.gps.at = now;
  car.gps.courseValid = gps.course.isValid() && gps.speed.isValid() && gps.speed.age() < 1500;
  car.gps.courseAt = now - gps.course.age();
  car.gps.course = gpsStats.course; car.gps.speedKmh = gpsStats.speed;
  if (navTarget.set && gpsStats.locationValid) {
    car.gps.distance = TinyGPSPlus::distanceBetween(gpsStats.lat, gpsStats.lng, navTarget.lat, navTarget.lng);
    car.gps.bearing = TinyGPSPlus::courseTo(gpsStats.lat, gpsStats.lng, navTarget.lat, navTarget.lng);
  }
}

void controlTask(void *) {
  TickType_t wake = xTaskGetTickCount();
  int previousLeft = 999, previousRight = 999;
  for (;;) {
    lockState();
    uint32_t now = millis();
    readSensors(now);
    car.tick(now);
    int l = car.left * car.cfg.leftTrim / 100 * (car.cfg.invertLeft ? -1 : 1);
    int r = car.right * car.cfg.rightTrim / 100 * (car.cfg.invertRight ? -1 : 1);
    motor(ENA, IN1, IN2, l, previousLeft);
    motor(ENB, IN3, IN4, r, previousRight);
    unlockState();
    vTaskDelayUntil(&wake, pdMS_TO_TICKS(10));
  }
}

void reply(uint8_t id, const char *message, bool ok) {
  JsonDocument doc;
  doc["type"] = "notice"; doc["ok"] = ok; doc["message"] = message;
  String text; serializeJson(doc, text); ws.sendTXT(id, text);
}

// Validate all configurable values before replacing the live settings atomically.
bool readSettings(JsonObjectConst obj, Settings &s) {
  if (obj.isNull()) return false;
  for (JsonPairConst kv : obj) {
    const char *k = kv.key().c_str(); JsonVariantConst v = kv.value();
    bool found = false;
    #define READ_INT(name) if (!strcmp(k, #name)) { if (!v.is<int>()) return false; s.name = v.as<int>(); found = true; }
    READ_INT(speed) READ_INT(autoSpeed) READ_INT(turnSpeed)
    READ_INT(stopCm) READ_INT(resumeCm) READ_INT(obstacleCm) READ_INT(openingCm) READ_INT(verifyCm)
    READ_INT(goodSamples) READ_INT(extraDeg) READ_INT(pauseMs) READ_INT(searchMs)
    READ_INT(left90Ms) READ_INT(right90Ms)
    READ_INT(leftTrim) READ_INT(rightTrim)
    #undef READ_INT
    #define READ_BOOL(name) if (!strcmp(k, #name)) { if (!v.is<bool>()) return false; s.name = v.as<bool>(); found = true; }
    READ_BOOL(invertLeft) READ_BOOL(invertRight)
    #undef READ_BOOL
    #define READ_DOUBLE(name) if (!strcmp(k, #name)) { if (!v.is<double>()) return false; s.name = v.as<double>(); found = true; }
    READ_DOUBLE(arrivalM) READ_DOUBLE(courseMinKmh)
    #undef READ_DOUBLE
    if (!found) return false;
  }
  return s.valid();
}

void onSocket(uint8_t id, WStype_t type, uint8_t *payload, size_t length) {
  if (id >= WEBSOCKETS_SERVER_CLIENT_MAX) return;
  if (type == WStype_CONNECTED) {
    clientToken[id] = esp_random(); clientSequence[id] = 0;
    JsonDocument hello; hello["type"] = "hello"; hello["id"] = id;
    hello["token"] = clientToken[id]; hello["tick"] = millis();
    String text; serializeJson(hello, text); ws.sendTXT(id, text); return;
  }
  if (type == WStype_DISCONNECTED) {
    lockState();
    if (owner == id) { car.stop("CAR CONNECTION LOST"); car.linked = false; owner = -1; }
    unlockState(); clientToken[id] = 0; return;
  }
  if (type != WStype_TEXT || length > 1500) return;
  JsonDocument doc;
  if (deserializeJson(doc, payload, length) || !doc["op"].is<const char *>() ||
      !doc["token"].is<uint32_t>() || !doc["seq"].is<uint32_t>() || !doc["tick"].is<uint32_t>()) {
    reply(id, "Invalid command", false); return;
  }
  uint32_t now = millis(), seq = doc["seq"], stamp = doc["tick"];
  const char *op = doc["op"];
  if (doc["token"].as<uint32_t>() != clientToken[id] || seq <= clientSequence[id] ||
      (strcmp(op, "stop") && age(now, stamp) > 500)) {
    reply(id, "Stale command rejected", false); return;
  }
  clientSequence[id] = seq;
  const char *message = "OK";
  bool ok = true, quiet = false;
  lockState();
  if (!strcmp(op, "stop")) {
    car.stop("EMERGENCY STOP"); // Any connected dashboard may stop the car.
  } else if (!strcmp(op, "claim")) {
    if (owner >= 0 && owner != id && car.linked && age(now, car.lastCommand) < COMMAND_TIMEOUT) {
      ok = false; message = "Another dashboard has control";
    } else {
      car.stop("CONTROL CONNECTED - ARM TO DRIVE"); owner = id; car.heartbeat(now);
      message = "Control connected";
    }
  } else if (owner != id) {
    ok = false; message = "Take control first";
  } else if (!car.linked || age(now, car.lastCommand) >= COMMAND_TIMEOUT) {
    car.stop("CAR CONNECTION LOST"); car.linked = false; owner = -1;
    ok = false; message = "Connection expired - take control again";
  } else if (!strcmp(op, "input")) {
    if (!doc["t"].is<int>() || !doc["s"].is<int>() || !doc["d"].is<bool>() ||
        doc["t"].as<int>() < -1 || doc["t"].as<int>() > 1 ||
        doc["s"].as<int>() < -1 || doc["s"].as<int>() > 1) {
      car.stop("INVALID CONTROL INPUT"); ok = false; message = "Invalid drive input";
    } else {
      // Anchor the lease to the echoed server time, so buffered traffic cannot extend it.
      car.heartbeat(stamp); car.manual(doc["t"], doc["s"], doc["d"], now); quiet = true;
    }
  } else if (!strcmp(op, "turnTest")) {
    ok = doc["direction"].is<int>() && doc["ms"].is<int>() && pwmReady &&
      car.startTurnTest(doc["direction"], doc["ms"], now);
    message = ok ? "Rotation test started" : "Test rejected: disarm, check LiDAR and use 100-5000 ms";
  } else if (!strcmp(op, "arm")) {
    ok = pwmReady && car.arm(now); message = ok ? "Motors armed" : "Cannot arm: check LiDAR and connection";
  } else if (!strcmp(op, "mode")) {
    int value = doc["value"].is<int>() ? doc["value"].as<int>() : -1;
    if (value < 0 || value > 3) { ok = false; message = "Invalid mode"; }
    else { car.setMode(value); message = "Mode selected - arm to start"; }
  } else if (!strcmp(op, "speed")) {
    int value = doc["value"].is<int>() ? doc["value"].as<int>() : -1;
    if (value < 60 || value > 255) { ok = false; message = "Invalid speed"; }
    else car.cfg.speed = value;
  } else if (!strcmp(op, "settings")) {
    Settings next = car.cfg;
    if (car.armed) { ok = false; message = "Stop / disarm before changing calibration"; }
    else if (!readSettings(doc["value"], next)) { ok = false; message = "Invalid settings or threshold order"; }
    else {
      if (next.turnSpeed != car.cfg.turnSpeed || next.leftTrim != car.cfg.leftTrim ||
          next.rightTrim != car.cfg.rightTrim || next.invertLeft != car.cfg.invertLeft ||
          next.invertRight != car.cfg.invertRight) car.testCompleted = false;
      car.cfg = next; message = "Settings applied (until restart)";
    }
  } else if (!strcmp(op, "homeSet")) {
    if (!car.gps.ready) { ok = false; message = "Cannot set home: GPS fix unavailable"; }
    else { home = {gpsStats.lat, gpsStats.lng, true}; message = "Home set"; }
  } else if (!strcmp(op, "homeClear")) {
    if (car.nav && car.goingHome) car.stop("NAVIGATION CANCELLED");
    home = {}; message = "Home cleared";
  } else if (!strcmp(op, "destination")) {
    if (!doc["lat"].is<double>() || !doc["lng"].is<double>()) { ok = false; message = "Enter latitude and longitude"; }
    else {
      double lat = doc["lat"], lng = doc["lng"];
      if (!isfinite(lat) || !isfinite(lng) || lat < -90 || lat > 90 || lng < -180 || lng > 180) {
        ok = false; message = "Coordinates out of range";
      } else {
        if (car.nav) car.stop("NAVIGATION CANCELLED");
        destination = {lat, lng, true}; message = "Destination set";
      }
    }
  } else if (!strcmp(op, "returnHome") || !strcmp(op, "navigate")) {
    bool homeward = !strcmp(op, "returnHome");
    Point target = homeward ? home : destination;
    if (!target.set) { ok = false; message = homeward ? "HOME NOT SET" : "DESTINATION NOT SET"; }
    else if (!car.gps.ready) { ok = false; message = gpsStats.warning; }
    else {
      navTarget = target;
      car.gps.distance = TinyGPSPlus::distanceBetween(gpsStats.lat, gpsStats.lng, target.lat, target.lng);
      car.gps.bearing = TinyGPSPlus::courseTo(gpsStats.lat, gpsStats.lng, target.lat, target.lng);
      // The explicit navigation button may arm, but only after all preflight checks.
      ok = pwmReady && car.lidar.fresh(now) && (car.armed || car.arm(now)) && car.startNavigation(homeward, now);
      message = ok ? "Navigation started" : "Check LiDAR and controller connection first";
    }
  } else if (!strcmp(op, "cancelNav")) {
    car.stop("NAVIGATION CANCELLED"); message = "Navigation cancelled";
  } else { ok = false; message = "Unknown command"; }
  unlockState();
  if (!quiet) reply(id, message, ok);
}

void telemetry() {
  lockState();
  Car c = car; GPSStats g = gpsStats;
  Point h = home, d = destination, target = navTarget;
  int controller = owner; uint32_t bad = tfmini.badChecksums;
  unlockState();
  uint32_t now = millis();
  JsonDocument doc;
  doc["type"] = "state"; doc["tick"] = now; doc["owner"] = controller;
  doc["armed"] = c.armed; doc["linked"] = c.linked; doc["mode"] = c.mode;
  doc["status"] = c.status; doc["left"] = c.left; doc["right"] = c.right;
  doc["override"] = c.overriding; doc["autoState"] = int(c.autoState);
  doc["clients"] = WiFi.softAPgetStationNum(); doc["dashboards"] = ws.connectedClients();
  doc["heap"] = ESP.getFreeHeap(); doc["uptime"] = now / 1000;
  JsonObject test = doc["test"].to<JsonObject>();
  test["running"] = c.testing; test["completed"] = c.testCompleted; test["id"] = c.testId;
  test["direction"] = c.testDirection; test["duration"] = c.testDuration;
  test["elapsed"] = c.testElapsed; test["power"] = c.testPower;
  JsonObject l = doc["lidar"].to<JsonObject>();
  l["valid"] = c.lidar.fresh(now); l["cm"] = c.lidar.cm; l["strength"] = c.lidar.strength;
  l["temp"] = c.lidar.temperature; l["age"] = age(now, c.lidar.at); l["bad"] = bad;
  l["blocked"] = c.blocked;
  if (!c.lidar.fresh(now)) l["cm"] = nullptr;
  if (!c.lidar.frameValid || age(now, c.lidar.at) >= LIDAR_TIMEOUT) { l["strength"] = nullptr; l["temp"] = nullptr; }
  if (!c.lidar.frameValid) l["age"] = nullptr;
  JsonObject j = doc["gps"].to<JsonObject>();
  j["ready"] = c.gps.ready; j["valid"] = g.locationValid && g.rmcOK && g.ggaOK && g.fixAge < 3000;
  j["warning"] = g.warning; j["chars"] = g.chars; j["passed"] = g.passed; j["failed"] = g.failed;
  j["satellites"] = g.satellites; j["hdop"] = g.hdop; j["lat"] = g.lat; j["lng"] = g.lng;
  j["speed"] = g.speed; j["course"] = g.course; j["age"] = g.fixAge;
  j["courseValid"] = j["valid"].as<bool>() && c.gps.courseValid && age(now, c.gps.courseAt) < 1500 && g.speed >= c.cfg.courseMinKmh;
  if (!j["valid"].as<bool>()) { j["lat"] = nullptr; j["lng"] = nullptr; }
  if (!g.satellitesValid) j["satellites"] = nullptr;
  if (!g.hdopValid) j["hdop"] = nullptr;
  if (!g.speedValid || !j["valid"].as<bool>()) j["speed"] = nullptr;
  if (!j["courseValid"].as<bool>() || !j["valid"].as<bool>()) j["course"] = nullptr;
  if (g.fixAge == UINT32_MAX) j["age"] = nullptr;
  JsonObject n = doc["nav"].to<JsonObject>();
  n["active"] = c.nav; n["homeward"] = c.goingHome; n["homeSet"] = h.set;
  n["homeLat"] = h.lat; n["homeLng"] = h.lng;
  n["homeDistance"] = h.set && g.locationValid ? TinyGPSPlus::distanceBetween(g.lat, g.lng, h.lat, h.lng) : 0;
  n["homeBearing"] = h.set && g.locationValid ? TinyGPSPlus::courseTo(g.lat, g.lng, h.lat, h.lng) : 0;
  n["destinationSet"] = d.set; n["destLat"] = d.lat; n["destLng"] = d.lng;
  n["targetSet"] = target.set; n["targetLat"] = target.lat; n["targetLng"] = target.lng;
  n["distance"] = c.gps.distance; n["bearing"] = c.gps.bearing;
  if (!h.set) { n["homeLat"] = nullptr; n["homeLng"] = nullptr; }
  if (!d.set) { n["destLat"] = nullptr; n["destLng"] = nullptr; }
  if (!target.set) { n["targetLat"] = nullptr; n["targetLng"] = nullptr; }
  if (!h.set || !c.gps.ready) { n["homeDistance"] = nullptr; n["homeBearing"] = nullptr; }
  if (!target.set || !c.gps.ready) { n["distance"] = nullptr; n["bearing"] = nullptr; }
  JsonObject s = doc["settings"].to<JsonObject>();
  #define WRITE_SETTING(name) s[#name] = c.cfg.name;
  WRITE_SETTING(speed) WRITE_SETTING(autoSpeed) WRITE_SETTING(turnSpeed)
  WRITE_SETTING(stopCm) WRITE_SETTING(resumeCm) WRITE_SETTING(obstacleCm)
  WRITE_SETTING(openingCm) WRITE_SETTING(verifyCm) WRITE_SETTING(goodSamples)
  WRITE_SETTING(extraDeg) WRITE_SETTING(left90Ms) WRITE_SETTING(right90Ms)
  WRITE_SETTING(pauseMs) WRITE_SETTING(searchMs)
  WRITE_SETTING(leftTrim) WRITE_SETTING(rightTrim) WRITE_SETTING(invertLeft) WRITE_SETTING(invertRight)
  WRITE_SETTING(arrivalM) WRITE_SETTING(courseMinKmh)
  #undef WRITE_SETTING
  String text; serializeJson(doc, text); ws.broadcastTXT(text);
}

void setup() {
  Serial.begin(115200);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  digitalWrite(ENA, LOW); digitalWrite(ENB, LOW);
  for (int pin : {IN1, IN2, IN3, IN4}) { pinMode(pin, OUTPUT); digitalWrite(pin, LOW); }
  bool a = ledcAttach(ENA, PWM_HZ, 8), b = ledcAttach(ENB, PWM_HZ, 8);
  pwmReady = a && b;
  if (!pwmReady) { Serial.println("PWM setup failed. Motors disabled."); return; }
  ledcWrite(ENA, 0); ledcWrite(ENB, 0);
  stateMutex = xSemaphoreCreateMutex();
  if (!stateMutex) { pwmReady = false; Serial.println("Mutex allocation failed"); return; }
  lidarUart.setRxBufferSize(512); gpsUart.setRxBufferSize(512);
  // TX pins are unused and physically disconnected. Explicit pins avoid default UART1 flash pins.
  lidarUart.begin(115200, SERIAL_8N1, LIDAR_RX, 19);
  gpsUart.begin(9600, SERIAL_8N1, GPS_RX, 17);
  if (xTaskCreatePinnedToCore(controlTask, "motor-safety", 6144, nullptr, 3, nullptr, 1) != pdPASS) {
    pwmReady = false; Serial.println("Control task failed. Motors disabled."); return;
  }
  WiFi.mode(WIFI_AP); WiFi.setSleep(false);
  if (!WiFi.softAP(AP_SSID, AP_PASSWORD, 6, false, 4)) {
    Serial.println("Access point failed. Motors remain disarmed."); return;
  }
  http.on("/", HTTP_GET, []() {
    http.sendHeader("Cache-Control", "no-store");
    http.sendHeader("X-Content-Type-Options", "nosniff");
    http.send_P(200, "text/html; charset=utf-8", DASHBOARD);
  });
  http.onNotFound([]() { http.send(404, "text/plain", "Not found"); });
  const char *headers[] = {"Origin"};
  ws.onValidateHttpHeader([](String name, String value) {
    return name != "Origin" || value == "http://" + WiFi.softAPIP().toString();
  }, headers, 1);
  ws.begin(); ws.onEvent(onSocket); http.begin();
  Serial.print("Connect to "); Serial.println(AP_SSID);
  Serial.print("Dashboard: http://"); Serial.println(WiFi.softAPIP());
}

void loop() {
  if (!pwmReady || !stateMutex) { delay(100); return; }
  ws.loop(); http.handleClient();
  static uint32_t sentAt = 0;
  if (age(millis(), sentAt) >= 150) { sentAt = millis(); telemetry(); }
  delay(1);
}
