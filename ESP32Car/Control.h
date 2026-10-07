#pragma once
#include <stdint.h>
#include <math.h>
#include <string.h>

// All times are unsigned differences, including across millis() rollover.
constexpr uint32_t COMMAND_TIMEOUT = 700, LIDAR_TIMEOUT = 200;
inline uint32_t age(uint32_t now, uint32_t then) { return now - then; }
inline int bounded(int n, int lo, int hi) { return n < lo ? lo : n > hi ? hi : n; }

struct Settings {
  int speed = 150, autoSpeed = 110, turnSpeed = 115;
  int stopCm = 50, resumeCm = 65, obstacleCm = 55, openingCm = 120, verifyCm = 95;
  int goodSamples = 5, extraDeg = 25, pauseMs = 220, searchMs = 6000;
  // Initial guesses, not angle measurements. Calibrate on the actual surface and battery.
  int left90Ms = 600, right90Ms = 600;
  int leftTrim = 100, rightTrim = 100;
  bool invertLeft = false, invertRight = false;
  double arrivalM = 7, courseMinKmh = 1.5;
  bool valid() const {
    return speed >= 60 && speed <= 255 && autoSpeed >= 60 && autoSpeed <= 180 &&
      turnSpeed >= 60 && turnSpeed <= 200 && stopCm >= 20 && stopCm <= 200 &&
      resumeCm > stopCm && resumeCm <= 300 && obstacleCm >= 25 && obstacleCm <= 250 &&
      verifyCm > obstacleCm && openingCm >= verifyCm && openingCm <= 1000 &&
      goodSamples >= 3 && goodSamples <= 30 && extraDeg >= 0 && extraDeg <= 90 &&
      left90Ms >= 100 && left90Ms <= 5000 && right90Ms >= 100 && right90Ms <= 5000 &&
      pauseMs >= 100 && pauseMs <= 1000 && searchMs >= 1000 && searchMs <= 15000 &&
      leftTrim >= 60 && leftTrim <= 120 && rightTrim >= 60 && rightTrim <= 120 &&
      isfinite(arrivalM) && arrivalM >= 5 && arrivalM <= 20 &&
      isfinite(courseMinKmh) && courseMinKmh >= 1 && courseMinKmh <= 5;
  }
  uint32_t extraTurnMs(int direction) const {
    return uint32_t((direction > 0 ? right90Ms : left90Ms) * extraDeg / 90);
  }
};

struct LidarReading {
  uint16_t cm = 0, strength = 0;
  float temperature = 0;
  uint32_t at = 0, serial = 0;
  bool valid = false, frameValid = false;
  bool fresh(uint32_t now) const { return valid && age(now, at) < LIDAR_TIMEOUT; }
};

struct TFmini {
  uint8_t bytes[9] = {}, size = 0;
  uint32_t badChecksums = 0;
  LidarReading reading;
  void feed(uint8_t b, uint32_t now) {
    if (size == 9) { memmove(bytes, bytes + 1, 8); size = 8; }
    bytes[size++] = b;
    if (size != 9 || bytes[0] != 0x59 || bytes[1] != 0x59) return;
    uint8_t sum = 0;
    for (int i = 0; i < 8; ++i) sum += bytes[i];
    if (sum != bytes[8]) {
      ++badChecksums; ++reading.serial; reading.valid = reading.frameValid = false; return;
    }
    reading.cm = bytes[2] | (uint16_t(bytes[3]) << 8);
    reading.strength = bytes[4] | (uint16_t(bytes[5]) << 8);
    reading.temperature = (bytes[6] | (uint16_t(bytes[7]) << 8)) / 8.0f - 256;
    reading.at = now; ++reading.serial; reading.frameValid = true;
    reading.valid = reading.cm >= 10 && reading.cm <= 1200 &&
      reading.strength >= 100 && reading.strength != 65535;
    size = 0;
  }
};

struct GPSReading {
  bool ready = false, courseValid = false;
  uint32_t at = 0, courseAt = 0;
  double distance = 0, bearing = 0, course = 0, speedKmh = 0;
};

enum class AutoState { Cruise, Brake, Search, Extra, Verify, Retry };

struct Car {
  Settings cfg;
  LidarReading lidar;
  GPSReading gps;
  int mode = 1, left = 0, right = 0, throttle = 0, steer = 0;
  bool drift = false, armed = false, linked = false, blocked = true;
  bool overriding = false, nav = false, goingHome = false;
  bool testing = false, testCompleted = false;
  uint32_t testAt = 0, testDuration = 0, testElapsed = 0, testId = 0;
  int testDirection = 1, testPower = 0;
  uint32_t lastCommand = 0, releasedAt = 0, phaseAt = 0, searchAt = 0;
  uint32_t usedFrame = 0, acquireAt = 0;
  int good = 0, searchDirection = 1, nextDirection = 1;
  AutoState autoState = AutoState::Cruise;
  const char *status = "DISARMED";

  void observeLidar(const LidarReading &reading) {
    lidar = reading;
    if (usedFrame == lidar.serial) return;
    usedFrame = lidar.serial;
    if (autoState != AutoState::Search && autoState != AutoState::Verify) return;
    int threshold = autoState == AutoState::Search ? cfg.openingCm : cfg.verifyCm;
    good = lidar.valid && lidar.cm >= threshold ? bounded(good + 1, 0, cfg.goodSamples) : 0;
  }

  void heartbeat(uint32_t now) { linked = true; lastCommand = now; }
  void stop(const char *why) {
    armed = nav = overriding = testing = false;
    throttle = steer = left = right = 0; drift = false;
    autoState = AutoState::Cruise; status = why;
  }
  bool arm(uint32_t now) {
    if (testing) return false;
    if (!linked || age(now, lastCommand) >= COMMAND_TIMEOUT) return false;
    if (mode >= 2 && !lidar.fresh(now)) { status = "LIDAR DATA LOST"; return false; }
    throttle = steer = 0; drift = overriding = false;
    autoState = AutoState::Cruise; armed = true; status = "ARMED";
    return true;
  }
  void setMode(int value) { stop("MODE CHANGED - ARM TO DRIVE"); mode = value; }
  void manual(int t, int s, bool d, uint32_t now) {
    if (testing) { if (t || s) stop("ROTATION TEST CANCELLED"); return; }
    if (!armed) return;
    if ((t || s) && nav) {
      nav = false; mode = 1; autoState = AutoState::Cruise;
      status = "NAVIGATION CANCELLED - MANUAL";
    }
    if (mode == 2) return;
    bool wasMoving = throttle || steer;
    throttle = t; steer = s; drift = d;
    if (mode == 3 && (t || s)) overriding = true;
    if (mode == 3 && wasMoving && !t && !s) {
      releasedAt = now; left = right = 0;
      autoState = AutoState::Cruise;
    }
  }
  bool startNavigation(bool home, uint32_t now) {
    if (testing || !armed || !linked || age(now, lastCommand) >= COMMAND_TIMEOUT ||
        !gps.ready || age(now, gps.at) >= 3000 || !lidar.fresh(now)) return false;
    nav = true; goingHome = home; throttle = steer = 0; overriding = false;
    autoState = AutoState::Cruise; acquireAt = now; status = "ACQUIRING COURSE";
    return true;
  }
  bool startTurnTest(int direction, int duration, uint32_t now) {
    if (armed || testing || !linked || age(now, lastCommand) >= COMMAND_TIMEOUT ||
        !lidar.fresh(now) || (direction != -1 && direction != 1) || duration < 100 || duration > 5000) return false;
    stop("ROTATION TEST RUNNING - ANGLE UNMEASURED");
    testing = armed = true; testCompleted = false; testAt = now;
    testDirection = direction; testDuration = duration; testElapsed = 0;
    testPower = cfg.turnSpeed; ++testId;
    return true;
  }
  void rotate() { left = searchDirection * cfg.turnSpeed; right = -left; }
  void beginSearch(uint32_t now) {
    autoState = AutoState::Search; searchAt = phaseAt = now;
    good = 0; usedFrame = lidar.serial;
  }
  // Returns true only when the front is verified clear for forward travel.
  bool avoidance(uint32_t now) {
    switch (autoState) {
      case AutoState::Cruise:
        if (lidar.cm > cfg.obstacleCm) return true;
        searchDirection = nextDirection; nextDirection = -nextDirection;
        autoState = AutoState::Brake; phaseAt = now; status = "OBSTACLE - STOPPING";
        break;
      case AutoState::Brake:
        if (age(now, phaseAt) >= uint32_t(cfg.pauseMs)) beginSearch(now);
        break;
      case AutoState::Search:
        status = searchDirection > 0 ? "SEARCHING RIGHT" : "SEARCHING LEFT";
        if (age(now, searchAt) >= uint32_t(cfg.searchMs)) {
          autoState = AutoState::Retry; phaseAt = now; break;
        }
        observeLidar(lidar);
        if (good >= cfg.goodSamples) { autoState = AutoState::Extra; phaseAt = now; }
        rotate(); break;
      case AutoState::Extra:
        status = "CLEARANCE TURN";
        if (age(now, phaseAt) < cfg.extraTurnMs(searchDirection)) { rotate(); break; }
        autoState = AutoState::Verify; phaseAt = now; good = 0; usedFrame = lidar.serial;
        break;
      case AutoState::Verify:
        status = "VERIFYING OPENING";
        observeLidar(lidar);
        if (age(now, phaseAt) >= uint32_t(cfg.pauseMs) && good >= cfg.goodSamples) {
          autoState = AutoState::Cruise; acquireAt = now;
          return true;
        }
        if (age(now, phaseAt) >= 1000) beginSearch(now);
        break;
      case AutoState::Retry:
        status = "NO OPENING - WAITING";
        if (age(now, phaseAt) >= 1000) beginSearch(now);
        break;
    }
    return false;
  }
  void tick(uint32_t now) {
    left = right = 0;
    if (testing) testElapsed = age(now, testAt);
    if (!linked || age(now, lastCommand) >= COMMAND_TIMEOUT) {
      if (linked || armed) stop("CAR CONNECTION LOST");
      linked = false; return;
    }
    if (!armed) return;
    const bool fresh = lidar.fresh(now);
    if (testing) {
      if (!fresh) { stop("LIDAR LOST - ROTATION TEST CANCELLED"); return; }
      if (testElapsed >= testDuration) {
        testElapsed = testDuration; testCompleted = true;
        stop("ROTATION TEST COMPLETE - MEASURE THE ANGLE"); return;
      }
      left = testDirection * testPower; right = -left;
      return;
    }
    if (!fresh || lidar.cm <= cfg.stopCm) blocked = true;
    else if (lidar.cm >= cfg.resumeCm) blocked = false;
    if (nav && (!gps.ready || age(now, gps.at) >= 3000)) { stop("GPS FIX LOST OR STALE"); return; }
    if (mode == 3 && overriding && !throttle && !steer) {
      if (age(now, releasedAt) < 500) { status = "OVERRIDE - RESUMING SOON"; return; }
      overriding = false;
    }
    if (!nav && (mode < 2 || (mode == 3 && overriding))) {
      if (throttle > 0 && mode != 0 && blocked) {
        status = fresh ? "FORWARD BLOCKED" : "LIDAR DATA LOST"; return;
      }
      status = (throttle || steer) ? "MANUAL DRIVE" : "READY";
      if (!throttle) { left = steer * cfg.turnSpeed; right = -left; }
      else {
        left = right = throttle * cfg.speed;
        // Differential turn: a reduced inside wheel, or a stopped inside wheel for drift.
        int inside = drift ? 0 : throttle * cfg.speed * 40 / 100;
        if (steer < 0) left = inside;
        if (steer > 0) right = inside;
      }
      return;
    }
    if (!fresh) { stop("LIDAR DATA LOST"); return; }
    if (nav && gps.distance <= cfg.arrivalM) {
      stop(goingHome ? "HOME REACHED" : "DESTINATION REACHED"); return;
    }
    if (!avoidance(now)) return;
    left = right = cfg.autoSpeed;
    if (!nav) { status = "AUTO CRUISE"; return; }
    const bool movingCourse = gps.courseValid && age(now, gps.courseAt) < 1500 &&
      int32_t(gps.courseAt - acquireAt) >= 0 && gps.speedKmh >= cfg.courseMinKmh;
    if (!movingCourse) {
      status = "ACQUIRING COURSE";
      // ponytail: GPS-only heading needs a short forward probe; add a compass for stationary heading.
      if (age(now, acquireAt) >= 4000) stop("NO RELIABLE COURSE - NAVIGATION STOPPED");
      return;
    }
    acquireAt = gps.courseAt;
    double error = fmod(gps.bearing - gps.course + 540.0, 360.0) - 180.0;
    int reduction = int(fmin(fabs(error) / 90.0, 1.0) * cfg.autoSpeed * 0.65);
    if (error < -8) left -= reduction;
    if (error > 8) right -= reduction;
    status = goingHome ? "RETURNING HOME" : "NAVIGATING";
  }
};
