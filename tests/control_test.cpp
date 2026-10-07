#include "../ESP32Car/Control.h"
#include <cassert>
#include <cstdio>

static void ready(Car &c, uint32_t now = 1000) {
  c.lidar = {200, 300, 25, now, 1, true};
  c.heartbeat(now);
  assert(c.arm(now));
}

int main() {
  Car rotation;
  rotation.heartbeat(1000); rotation.lidar = {200,300,25,1000,1,true};
  assert(rotation.startTurnTest(1, 600, 1000));
  assert(!rotation.startTurnTest(1, 600, 1001)); // No queued/restarted test.
  rotation.tick(1000); assert(rotation.left > 0 && rotation.right < 0);
  rotation.manual(0, 0, false, 1100); // Neutral heartbeats must not cancel the timer.
  rotation.heartbeat(1500); rotation.lidar.at = 1500; rotation.tick(1599);
  assert(rotation.testing);
  rotation.tick(1600); assert(!rotation.testing && !rotation.armed && rotation.testCompleted);
  assert(rotation.left == 0 && rotation.testElapsed == 600);
  rotation.lidar.at = 1600; assert(rotation.startTurnTest(-1, 400, 1600));
  rotation.tick(1601); assert(rotation.left < 0 && rotation.right > 0);
  rotation.stop("EMERGENCY STOP"); rotation.tick(1610); assert(!rotation.testing && !rotation.armed);
  assert(!rotation.testCompleted); // Aborted runs cannot calibrate a 90 degree turn.
  assert(!rotation.startTurnTest(2, 600, 1610));
  assert(!rotation.startTurnTest(1, 0, 1610));
  assert(!rotation.startTurnTest(1, 5001, 1610));
  assert(rotation.startTurnTest(1, 1000, 1610));
  rotation.tick(2200); assert(!rotation.armed && !rotation.testing); // Deadman in testing mode.
  rotation.heartbeat(2300); rotation.lidar.at = 2300;
  assert(rotation.startTurnTest(1, 600, 2300));
  rotation.lidar.valid = false; rotation.tick(2301); assert(!rotation.testing && !rotation.armed);
  Settings calibrated; calibrated.right90Ms = 900; calibrated.left90Ms = 600; calibrated.extraDeg = 30;
  assert(calibrated.extraTurnMs(1) == 300 && calibrated.extraTurnMs(-1) == 200);

  Car c;
  ready(c);
  c.manual(1, 0, false, 1000);
  c.tick(1000);
  assert(c.left > 0 && c.right > 0);
  c.tick(1700);
  assert(!c.armed && c.left == 0 && c.right == 0);
  c.heartbeat(1701); c.tick(1701);
  assert(!c.armed); // Reconnection must never restart motors.

  c = Car(); ready(c);
  c.lidar.cm = 45;
  c.manual(1, -1, false, 1000); c.tick(1000);
  assert(c.left == 0 && c.right == 0);
  c.manual(-1, -1, false, 1000); c.tick(1000);
  assert(c.left < 0 && c.right < 0);
  c.manual(0, 1, false, 1000); c.tick(1000);
  assert(c.left > 0 && c.right < 0);
  c.manual(1, 0, false, 1000);
  c.lidar.cm = 60; c.tick(1000); assert(c.left == 0);
  c.lidar.cm = 65; c.tick(1000); assert(c.left > 0);
  c.lidar.valid = false; c.tick(1000); assert(c.left == 0);
  c.mode = 0; c.tick(1000); assert(c.left > 0);

  c = Car(); c.mode = 2; ready(c); c.tick(1000);
  assert(c.left > 0);
  c.lidar.cm = 40; c.tick(1001); assert(c.left == 0);
  c.heartbeat(1300); c.lidar.at = 1300; c.tick(1300); c.tick(1301);
  assert(c.left > 0 && c.right < 0);
  c.lidar.cm = 150; c.lidar.serial++; c.tick(1302);
  for (int i = 0; i < 10; ++i) c.tick(1303);
  assert(c.autoState == AutoState::Search); // Same frame cannot count repeatedly.
  // An intervening near reading in the same UART drain resets the good-frame run.
  LidarReading sample = c.lidar;
  for (int i = 0; i < 4; ++i) { ++sample.serial; c.observeLidar(sample); }
  sample.cm = 40; ++sample.serial; c.observeLidar(sample);
  sample.cm = 150; ++sample.serial; c.observeLidar(sample);
  c.tick(1304); assert(c.autoState == AutoState::Search && c.good == 1);
  for (int i = 0; i < 5; ++i) { c.lidar.serial++; c.tick(1310 + i); }
  assert(c.autoState == AutoState::Extra);
  c.lidar.valid = false; c.tick(1316);
  assert(!c.armed && c.left == 0 && c.right == 0);

  c = Car(); c.mode = 3; ready(c); c.tick(1000);
  c.manual(0, -1, false, 1010); c.tick(1010);
  assert(c.left < 0 && c.right > 0 && c.overriding);
  c.manual(0, 0, false, 1020); c.tick(1020); assert(c.left == 0);
  c.heartbeat(1519); c.lidar.at = 1519; c.tick(1519); assert(c.left == 0);
  c.tick(1520); assert(c.left > 0 && !c.overriding);
  c.stop("STOPPED"); c.heartbeat(1550); c.tick(1550); assert(!c.armed);

  c = Car(); ready(c);
  c.gps.ready = true; c.gps.at = 1000; c.gps.distance = 100;
  assert(c.startNavigation(false, 1000));
  c.tick(1000); assert(c.left > 0); // Bounded, LiDAR-protected course acquisition.
  c.gps.ready = false; c.tick(1001);
  assert(!c.nav && !c.armed && c.left == 0);

  c = Car(); ready(c); c.gps.ready = true; c.gps.at = 1000; c.gps.distance = 100;
  assert(c.startNavigation(false, 1000));
  for (uint32_t now = 1000; now <= 5000; now += 100) {
    c.heartbeat(now); c.lidar.at = now; c.gps.at = now; c.tick(now);
  }
  assert(!c.armed && !c.nav && c.left == 0); // Course-acquisition timeout.
  c = Car(); c.mode = 2; ready(c); c.lidar.cm = 40; c.tick(1000);
  c.heartbeat(1250); c.lidar.at = 1250; c.tick(1250);
  for (uint32_t now = 1300; now <= 7300; now += 100) {
    c.heartbeat(now); c.lidar.at = now; c.tick(now);
  }
  assert(c.autoState == AutoState::Retry && c.left == 0 && c.right == 0);
  assert(c.nextDirection == -1);
  c.autoState = AutoState::Cruise; c.tick(7301);
  assert(c.searchDirection == -1); // Alternate the next obstacle search.
  Settings cfg; assert(cfg.valid());
  cfg.resumeCm = cfg.stopCm; assert(!cfg.valid());
  cfg = Settings(); cfg.arrivalM = NAN; assert(!cfg.valid());
  c = Car(); ready(c); c.gps.ready = true; c.gps.at = 1000; c.gps.distance = 4;
  assert(c.startNavigation(true, 1000)); c.tick(1000);
  assert(!c.nav && !c.armed && c.left == 0);

  c = Car(); ready(c, 0xffffff00u); c.mode = 0;
  c.manual(1, 0, false, 0xffffff00u); c.tick(0x000001bcu);
  assert(!c.armed); // millis rollover.

  TFmini parser;
  uint8_t frame[] = {0x59,0x59,100,0,200,0,0,8,0};
  for (int i = 0; i < 8; ++i) frame[8] += frame[i];
  for (auto b : frame) parser.feed(b, 42);
  assert(parser.reading.valid && parser.reading.cm == 100 && parser.reading.at == 42);
  frame[8] ^= 1;
  for (auto b : frame) parser.feed(b, 43);
  assert(!parser.reading.valid && parser.badChecksums == 1);
  frame[2] = 255; frame[3] = 255; frame[8] = 0;
  for (int i = 0; i < 8; ++i) frame[8] += frame[i];
  for (auto b : frame) parser.feed(b, 44);
  assert(!parser.reading.valid);
  frame[2] = 100; frame[3] = 0; frame[8] = 0;
  for (int i = 0; i < 8; ++i) frame[8] += frame[i];
  parser.feed(0x59, 45); parser.feed(0x23, 45); // Partial/noisy frame.
  for (auto b : frame) parser.feed(b, 46);
  assert(parser.reading.valid && parser.reading.cm == 100);
  std::puts("PASS: timed rotation/repeat/cancel/deadman/LiDAR loss, calibrated clearance duration, manual safety, autonomous search, GPS faults/arrival, rollover, TFmini parser");
}
