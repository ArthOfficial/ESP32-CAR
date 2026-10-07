# TRAIL / 32 — ESP32 RC car

An Arduino IDE sketch for your ESP32-WROOM-32, L298N, TFmini-S and NEO-6M. The ESP32 hosts its own Wi-Fi network and the complete UTF-8 dashboard. No internet, CDN, filesystem upload or phone app is needed.

## Upload with Arduino IDE

1. Open **`ESP32Car/ESP32Car.ino`**. Keep `Control.h` and `Dashboard.h` in that same folder.
2. In **Preferences → Additional Boards Manager URLs**, add:
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. In Boards Manager, install **esp32 by Espressif Systems**, version **3.3.12** (the version compiled here). This sketch uses the **3.x** PWM API.
4. In Library Manager, install:

   | Library | Author | Tested version |
   |---|---|---|
   | TinyGPSPlus | Mikal Hart | 1.0.3 |
   | WebSockets | Markus Sattler | 2.7.2 |
   | ArduinoJson | Benoit Blanchon | 7.4.3 |

5. Select **ESP32 Dev Module**, your board's COM port, **4 MB flash**, and the default partition scheme. Use upload speed **115200** if a faster upload fails.
6. Change `AP_PASSWORD` near the top of the sketch. Upload, then open Serial Monitor at **115200 baud**. If your board needs it, hold **BOOT** during the upload's “Connecting…” stage.
7. On your phone, join **ESP32-Rover**. The supplied password is **`rover-drive-32`**. Accept staying connected to this network without internet.
8. Open **http://192.168.4.1/** in the phone browser. The page connects automatically; press **Arm motors** to drive. A mode change stops and disarms first. **Start auto** explicitly starts an autonomous mode.

The firmware has been compiled, and its control logic and browser behaviour have been tested on this computer. It has **not been uploaded to or road-tested on your car**.

The default ESP32 Dev Module partition fits this sketch. Static RAM usage excludes runtime allocations. Browser checks cover 1440×1000, 390×844, 844×390 and 667×375.

## Wiring

| Module connection | ESP32 GPIO |
|---|---:|
| L298N ENA — left motor PWM | 25 |
| L298N IN1 / IN2 | 26 / 27 |
| L298N IN3 / IN4 | 14 / 32 |
| L298N ENB — right motor PWM | 33 |
| TFmini-S TX / green, 115200 baud | 18 |
| NEO-6M TX, 9600 baud | 16 |

- **Remove the L298N ENA and ENB jumpers** before using PWM. Connect the left motor(s) to OUT1/OUT2 and the right motor(s) to OUT3/OUT4.
- Keep all grounds common. Supply the sensors from regulated 5 V as specified in your notes; use the appropriate separate motor supply. Do not power motors from the ESP32's 3.3 V output.
- TFmini-S RX/white and GPS RX remain disconnected. GPIO19 and GPIO17 are the unused UART TX assignments; leave them unconnected too.
- ESP32 GPIO signals are 3.3 V. TFmini-S's UART is 3.3 V; confirm your particular GPS breakout's TX logic level before connecting it.
- Keep the TFmini-S in its factory **UART, 115200 baud, binary 9-byte, centimetre output** mode. Its disconnected RX means this sketch cannot reconfigure it.
- Fit approximately **10 kΩ pull-downs on ENA and ENB** if your board does not already provide them, so the bridge stays disabled during boot/reset before firmware takes control.

## Phone controls

Landscape places **forward/reverse on the left**, **left/right on the right**, and the LiDAR car diagram and drift buttons in the centre. Portrait also works; rotate the phone naturally or use the optional full-screen button. Browser support determines whether full screen is available.

The page starts in **black/dark mode**. The sun/moon button switches to light mode and remembers your choice on that browser. All sensor values come from ESP32 telemetry. Missing or stale values show **—**; a disconnected page clears its telemetry and disables driving. There is no simulated telemetry generator or demo mode in the uploaded dashboard. Motor PWM and timing values are commanded settings, not measured speed or angle.

- Hold a direction; release it to remove that input. Holding throttle and steering together makes a curved turn. Releasing steering while still holding throttle continues straight.
- Left/right without throttle rotates in place. Drift is a tight differential turn with the inside wheel stopped; actual sliding depends on the chassis and surface.
- Keyboard: **WASD or arrow keys**; **Q/E** for drift; **Space** for stop.
- **STOP** brakes, cancels navigation and disarms. It never automatically restarts. Switching apps, hiding the page, rotating the phone or opening the console also sends a stop.
- **Console ☰** opens the right-side overlay with navigation, settings and full telemetry. Opening it disarms first. The explicit **Return home / Start navigation** buttons can arm and start navigation from that drawer after all checks pass.
- One dashboard owns driving control at a time. Other connected dashboards are viewers and can still emergency-stop. After the owner's lease expires another dashboard may take control. A reconnected car stays disarmed.

The LiDAR light means **fresh, valid ranging data**, not a controllable headlight or laser switch. The centre graphic shows one front return and a schematic distance scale. It is **not a 360° scan or a map**; the sides and rear are unmeasured.

## Modes and priorities

| Mode | Behaviour |
|---|---|
| 0 · Manual | All hold controls; LiDAR does not block driving. |
| 1 · Manual + LiDAR | Forward and forward turns stop at ≤50 cm or on invalid/stale LiDAR; forward becomes available again at ≥65 cm. Reverse and rotation remain available. |
| 2 · Full auto | Cruises at reduced power. At ≤55 cm: stop, rotate, find ≥120 cm using 5 consecutive sensor frames, make the calibrated extra clearance turn, settle, verify ≥95 cm, then continue. |
| 3 · Auto + override | Same autonomous behaviour. Manual input takes priority with forward LiDAR protection. Release stops; autonomous driving resumes after 500 ms. STOP disarms instead. |

Search direction alternates between obstacles. A 6-second unsuccessful search stops, waits 1 second, and retries. Invalid or missing LiDAR while autonomous/navigation is active disarms the car; recovery requires an explicit start. Mode 3's reverse/rotation escape controls remain available during a manual override.

An independent FreeRTOS motor task checks safety every 10 ms, so HTTP page serving cannot hold up the stop logic. The dashboard sends current input every 120 ms; no movement sequence is queued by the application. The **700 ms controller lease** uses the echoed server timestamp, so delayed traffic cannot keep renewing an old command. Sequence numbers and per-connection tokens reject replayed/out-of-order commands, and commands echoing timestamps older than 500 ms are rejected. STOP is allowed even with an old timestamp. All modes, including autonomous navigation, need a live controller heartbeat.

LiDAR becomes stale after **200 ms**. Frames need valid checksums, in-range distance and usable strength. Search confirmation counts distinct frames and resets on an intervening close or invalid frame. Motor zero uses L298N dynamic braking; stopping distance still depends on speed, mass, traction and the driver module. Verify that the motors' braking/stall current is within the module's rating; ST specifies a 2 A maximum for fast braking. [L298 datasheet, table 5 and section 5.3](https://www.st.com/resource/en/datasheet/l298.pdf).

## GPS, home and destination

**Set home** stores the current acceptable GPS fix in RAM. Clear home removes it. Home, destination and calibration reset when the ESP32 restarts.

Navigation requires a set target, a live controller, valid LiDAR, and all of:

- A valid location less than 3 seconds old.
- Recent, explicitly valid RMC and GGA fix fields and checksum-valid NMEA reception.
- At least **4 satellites**, fresh satellite/HDOP data, and **HDOP ≤2.5**.

The drawer shows coordinates, satellites, HDOP, fix age, UART character count, passed/failed checksums, speed, course, home/target distances and bearings, and the navigation state. Character reception alone never enables navigation. Invalid/stale GPS during navigation cancels it and disarms the car.

Enter latitude and longitude to set a destination, then press **Start navigation**. Return home uses the saved home point. Both use a configurable **7 m arrival radius** and keep LiDAR obstacle avoidance active. Any manual direction cancels navigation and switches to Manual + LiDAR immediately; Cancel navigation stops and disarms.

**GPS-only navigation is experimental and needs a clear outdoor test area.** The NEO-6M provides course over ground, not stationary heading. The car first moves forward with LiDAR protection to acquire a course, then curves toward the target. After obstacle rotation, it reacquires course while moving. If a fresh course at ≥1.5 km/h cannot be acquired within 4 seconds, it stops and disarms. A compass/IMU is needed for dependable stationary heading; wheel encoders and additional obstacle sensors would improve path control. No precise rotate-by-degrees claim is made.

Coordinate entry is implemented. Internet map tiles, tap-to-map navigation and persistent NVS storage are left for a later version, as in your notes.

## Rotation testing and calibration

Open **Console → Rotation test** while the motors are disarmed. Each test is one timed in-place turn, using the applied rotation power and motor trims. The buttons target approximately 90°; the current hardware does **not measure the actual angle**. The initial left/right duration of 600 ms is a starting guess that needs calibration.

1. First check electrical directions with the wheels raised. For angle calibration, put the car on the actual driving surface in a clear area and mark its starting direction. Battery charge, grip and load affect the result.
2. Enter a conservative **Trial duration** and press **Test right ~90°**. It runs once, then brakes and disarms. The page reports the commanded duration, power and timed progress. A second press runs a second independent test; overlapping tests are rejected.
3. Measure the angle of that **single** turn and enter it in **Observed angle**. The page suggests `test duration × 90 / observed angle`. For example, **600 ms producing 72° suggests 750 ms**. This is an estimate; test the new duration again.
4. Press **Apply suggestion to right 90° timing**. It updates the live right-hand calibration. The trial duration also changes to the suggested value, so the next right test can check it. **Repeat last test once** deliberately uses the previous test's direction and duration, as its label states.
5. Repeat for left. Each direction has its own timing. Changing rotation power, trim or motor inversion requires a new completed test before deriving another suggestion.
6. The applied times immediately feed **Extra clearance turn (estimated °)** in autonomous LiDAR avoidance: `extra turn ms = direction's 90° time × extra angle / 90`. For example, 750 ms per right 90° with 30° extra means **250 ms** of extra right rotation. The main search continues until LiDAR finds an opening or its timeout expires; it does not rotate a fixed 90°.
7. Press **Copy applied rotation settings for Arduino**. Paste the displayed `car.cfg...` assignments inside `setup()`, immediately before the `xTaskCreatePinnedToCore(...)` call, then upload again to retain them as startup defaults. Clipboard access may be unavailable over the ESP32's HTTP page; the selectable code box always lets you copy manually.

Use angles from 5° to 360° for the suggestion. If a trial makes multiple full turns, shorten its duration first. The suggested and tested duration must stay between 100 and 5000 ms. Cancelled tests cannot produce calibration. **STOP TEST**, closing the drawer, connection loss, page hiding and invalid/stale LiDAR stop the test; it never resumes automatically.

Every dashboard configuration field has a description explaining what it controls and the effect of increasing or changing it. Live calibration applies until reboot unless you copy it into the sketch. Exact angle control needs heading feedback, such as a suitable gyro/IMU; timed turns will vary with the physical car.

The LiDAR diagram uses a **0–3 m scale measured from the front sensor**; returns beyond 3 m are marked at the edge while the distance readout shows their real value. It shows only the current front measurement. Building a dependable surrounding map additionally needs measured angle and vehicle position; timed rotation alone cannot supply that accuracy. [TFmini-S is a single-point ranging sensor with a narrow field of view](https://en.benewake.com/uploadfiles/2025/04/20250430175136263.pdf).

## First hardware check

1. Raise the wheels off the ground. Verify ENA/ENB jumpers are removed and the grounds are connected.
2. Connect the page; check that the car stays stopped before arming. Test Manual at low power. Verify forward, reverse and both rotation directions.
3. If one side is reversed, stop, open Console → Vehicle calibration → Motor trim, invert that side and apply. Use left/right trim to correct a consistent pull, then follow the rotation calibration procedure above.
4. Use Manual + LiDAR. Place a target in front: verify forward blocks at the stop distance, stays blocked in the hysteresis band, and resumes above the resume distance. Verify reverse escape.
5. While holding a direction, release the control, switch apps, then separately disconnect Wi-Fi. Each case must stop. Check that reconnecting does not move the car until you explicitly re-arm.
6. Test auto at low power with plenty of clearance and a reachable physical power switch. A single narrow front beam cannot protect the sides, rear, transparent objects or drop-offs. Tune stopping distances to the real stopping distance before ground driving.
7. Test GPS outdoors only after its diagnostics show a good fix. The GPS movement/course threshold may exceed the car's slowest stable speed; tune with real telemetry rather than assuming a stationary heading is valid.

## Local preview and checks

Run `node tools/preview.mjs`, then open **http://127.0.0.1:8080/**. This is an **offline layout preview**: readings stay blank and driving is disabled without ESP32 telemetry. Old `?demo=1` links also show blank readings. It serves the same HTML embedded in `Dashboard.h`, with no generated copy to maintain. Use **192.168.4.1** on the car's Wi-Fi for actual readings and controls.

Run the portable C++ logic checks with any C++17 compiler:

```sh
g++ -std=c++17 -Wall -Wextra tests/control_test.cpp -o control-test
./control-test
```

On this Windows workspace, the isolated tools are in ignored `.tools/`. The equivalent verified command is:

```powershell
$env:ZIG_GLOBAL_CACHE_DIR = "$PWD\.tools\zig-cache"
& .\.tools\zig-windows-x86_64-0.13.0\zig.exe c++ -std=c++17 tests/control_test.cpp -o .tools\control-test.exe
& .\.tools\control-test.exe
& .\.tools\arduino-cli\arduino-cli.exe compile --fqbn esp32:esp32:esp32 --config-file .tools\arduino-cli.yaml ESP32Car
```

`tests/dashboard_test.cjs` uses Playwright and the preview server to check dark/light switching, blank/stale readings, portrait/landscape layout, real multitouch events, keyboard/release handling, configuration descriptions, rotation tests/repeats/calibration/export, the drawer, emergency stop, and a mocked WebSocket link's heartbeat and disconnect behaviour. Sample telemetry exists only inside the test script, never in the uploaded sketch or preview server. Run `node tests/dashboard_test.cjs` with Playwright available; optionally set `BROWSER_PATH` to a Chromium browser executable. Screenshots go into ignored `test-results/`.

## References

- [Espressif Arduino LEDC API](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/ledc.html) — pin-based PWM for Arduino-ESP32 3.x.
- [Benewake TFmini-S manual](https://en.benewake.com/uploadfiles/2025/04/20250430175136263.pdf) — UART frames, checksum, signal validity, temperature and electrical levels.
- [TinyGPSPlus source](https://github.com/mikalhart/TinyGPSPlus) — NMEA parsing and GPS distance/bearing calculations.
- [WebSockets for Arduino](https://github.com/Links2004/arduinoWebSockets) — browser/controller transport.
