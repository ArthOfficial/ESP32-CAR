<div align="center">

![ESP32-CAR Hero Banner](./docs/images/hero-banner.jpg)

> **Autonomous & Wi-Fi controlled ESP32 smart rover featuring L298N motor control, TFmini-S LiDAR obstacle avoidance, and real-time distance telemetry.**

</div>

<div align="center">

# TRAIL / 32

### ESP32-powered RC rover with real-time LiDAR safety, GPS diagnostics, and a phone-first control console

[![Platform: ESP32](https://img.shields.io/badge/platform-ESP32--WROOM--32-1f6feb?style=for-the-badge&logo=espressif&logoColor=white)](https://www.espressif.com/)
[![Arduino](https://img.shields.io/badge/Arduino-IDE-00979D?style=for-the-badge&logo=arduino&logoColor=white)](https://www.arduino.cc/en/software)
[![Control](https://img.shields.io/badge/control-Wi--Fi%20dashboard-202936?style=for-the-badge)](#phone-dashboard)
[![LiDAR](https://img.shields.io/badge/sensor-TFmini--S-7a5cfa?style=for-the-badge)](#hardware-wiring)

**[Arduino setup](#arduino-ide-setup)** · **[Wiring](#hardware-wiring)** · **[Drive modes](#drive-modes)** · **[Calibration](#rotation-calibration)**

</div>

---

## What it does

TRAIL / 32 turns an ESP32-WROOM-32 into the control system for a differential-drive rover. The ESP32 creates its own Wi-Fi access point and serves a responsive control page directly from the firmware—no cloud service, mobile app, internet connection, or filesystem upload is needed.

The dashboard is built for a phone in landscape mode: throttle sits on the left, steering on the right, and the live front LiDAR view and drift controls stay in the middle. It also works in portrait orientation and supports keyboard controls on a computer.

| Capability | Included behaviour |
|---|---|
| **Motor control** | Differential drive through an L298N with PWM speed control and dynamic braking. |
| **Front safety** | TFmini-S frames are checksum-validated; stale or invalid ranging data is never presented as live data. |
| **Autonomous avoidance** | The rover stops, searches for a clear front opening, makes a calibrated clearance turn, then verifies space before continuing. |
| **GPS diagnostics** | NEO-6M data is accepted only with fresh, valid NMEA fields, a usable fix, at least four satellites, and HDOP ≤ 2.5. |
| **Rotation setup** | Timed left/right test turns calculate separate approximate 90° timing values for the real chassis. |
| **Safety link** | Releasing a control stops its input. A 700 ms controller timeout, disconnect, page hide, or emergency stop disarms the motors. |

> [!IMPORTANT]
> The dashboard shows **real ESP32 telemetry only**. A missing or stale reading is displayed as `—`; it is never replaced with a simulated value.

---

## Hardware

### Required parts

| Part | Purpose |
|---|---|
| ESP32-WROOM-32 development board | Runs the web console, motor control, LiDAR parser, and GPS parser. |
| L298N dual H-bridge module | Drives the left and right motor channels. |
| TFmini-S | Front-facing UART LiDAR distance sensor. |
| NEO-6M | UART GPS receiver for diagnostics, saved home, and experimental waypoint navigation. |
| Differential-drive chassis | Two independently driven sides; there is no steering servo. |
| Suitable motor battery and regulated sensor supply | Motor power must be separate from the ESP32 3.3 V rail. |

### Hardware wiring

| Device signal | ESP32 GPIO | Notes |
|---|---:|---|
| L298N `ENA` | `25` | Left motor PWM. Remove the ENA jumper. |
| L298N `IN1` | `26` | Left motor direction. |
| L298N `IN2` | `27` | Left motor direction. |
| L298N `IN3` | `14` | Right motor direction. |
| L298N `IN4` | `32` | Right motor direction. |
| L298N `ENB` | `33` | Right motor PWM. Remove the ENB jumper. |
| TFmini-S `TX` / green | `18` | UART RX at 115200 baud. |
| NEO-6M `TX` | `16` | UART RX at 9600 baud. |
| UART TX pins | `19` / `17` | Assigned internally for LiDAR / GPS UARTs; physically leave unconnected. |
| TFmini-S `RX` / white | — | Leave disconnected. |
| NEO-6M `RX` | — | Leave disconnected. |

### Electrical checklist

- Connect **every ground together**: ESP32, L298N logic ground, LiDAR, GPS, and motor supply ground.
- Remove the L298N **ENA** and **ENB** jumpers before using the ESP32 PWM pins.
- Connect left motor(s) to `OUT1/OUT2`, and right motor(s) to `OUT3/OUT4`.
- Power motors from a suitable motor supply. **Never power motors from the ESP32's 3.3 V output.**
- Supply the sensors with a regulated 5 V source as required by their modules. Confirm the GPS breakout's TX logic level is safe for the ESP32's 3.3 V input.
- Optional but recommended: add about **10 kΩ pull-down resistors** from ENA and ENB to ground so the bridge remains disabled while the ESP32 is booting.

> [!CAUTION]
> Perform the first direction tests with the wheels raised. Keep a reachable physical power switch available for every ground test.

---

## Arduino IDE setup

### 1. Install the ESP32 board package

1. Install [Arduino IDE](https://www.arduino.cc/en/software).
2. Open **File → Preferences**.
3. Paste this URL into **Additional Boards Manager URLs**:

   ```text
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```

4. Open **Tools → Board → Boards Manager**.
5. Search for **esp32** and install **esp32 by Espressif Systems**. This project was compiled with version **3.3.12** and uses the Arduino-ESP32 3.x PWM API.

### 2. Install Arduino libraries

Open **Sketch → Include Library → Manage Libraries**, then install:

| Library | Author | Verified version |
|---|---|---:|
| `TinyGPSPlus` | Mikal Hart | 1.0.3 |
| `WebSockets` | Markus Sattler | 2.7.2 |
| `ArduinoJson` | Benoit Blanchon | 7.4.3 |

### 3. Open and configure the sketch

1. Open [`ESP32Car/ESP32Car.ino`](ESP32Car/ESP32Car.ino) in Arduino IDE.
2. Keep [`Control.h`](ESP32Car/Control.h) and [`Dashboard.h`](ESP32Car/Dashboard.h) in the same `ESP32Car` folder.
3. Near the top of the sketch, change the access-point password before use:

   ```cpp
   const char *AP_PASSWORD = "rover-drive-32";
   ```

   Use at least eight characters.
4. Select **Tools → Board → esp32 → ESP32 Dev Module**.
5. Select your ESP32 COM port, set flash size to **4 MB**, and use the default partition scheme.

### 4. Upload and connect

1. Upload the sketch. Use **115200** upload speed if a higher speed is unreliable.
2. If the board waits at `Connecting…`, hold **BOOT** until upload begins.
3. Open Serial Monitor at **115200 baud** to see startup messages.
4. On your phone, join the Wi-Fi network **ESP32-Rover**.
5. Open [http://192.168.4.1](http://192.168.4.1) in a browser. It is normal for the phone to say this Wi-Fi has no internet.
6. Press **Take control**, then **Arm motors** when the live LiDAR status is healthy.

---

## Phone dashboard

The dashboard is embedded inside the firmware. It has dark and light themes, remembers the selected theme in the browser, and uses UTF-8 symbols for clear controls.

| Area | How it works |
|---|---|
| **Throttle** | Hold forward or reverse. Release to stop that input. |
| **Steering** | Hold left or right to steer while moving, or rotate in place with no throttle. |
| **Drift** | A tight differential turn with the inside wheel stopped. Surface grip determines whether the chassis actually slides. |
| **LiDAR panel** | Shows the current front return on a 0–3 m scale, plus the real distance value. Sides and rear are not measured. |
| **Console** | Opens GPS navigation, rotation testing, calibration, live diagnostics, and emergency stop. Opening it disarms the rover. |
| **Keyboard** | `WASD` or arrow keys drive; `Q` / `E` drift; `Space` emergency-stops. |

The middle panel is **not** a 360° map. A TFmini-S is one front-facing distance sensor. Accurate mapping needs measured heading and rover position in addition to distance samples.

---

## Drive modes

| Mode | Behaviour |
|---|---|
| **00 · Manual** | Direct hold-to-drive controls. LiDAR does not block movement. |
| **01 · Manual + LiDAR** | Forward motion and forward turns stop at **≤ 50 cm**. Forward becomes available again at **≥ 65 cm**. Reverse and in-place rotation remain available. |
| **02 · Full auto** | Cruises at reduced power. At **≤ 55 cm**, the rover brakes, searches for a clear opening, makes a calibrated extra turn, settles, verifies clearance, and resumes. |
| **03 · Auto + override** | Same avoidance behaviour as Full Auto, but holding a manual control takes priority. Releasing it stops, then autonomous motion can resume after 500 ms. |

During automatic searching, the rover requires five consecutive clear TFmini-S frames at or beyond **120 cm**, then verifies at least **95 cm** after turning. A search timeout pauses and retries; LiDAR loss disarms the rover.

---

## Rotation calibration

Timed turns are an estimate based on your motor power, battery, chassis, and driving surface. They are intentionally calibrated separately for left and right.

1. With the rover disarmed, open **Console → Rotation test**.
2. Set a conservative trial duration and run **Test right ~90°** once.
3. Measure the real angle of that single turn.
4. Enter the measured result in **Observed angle**.
5. Apply the suggestion. The console uses:

   ```text
   suggested 90° time = test duration × 90 ÷ observed angle
   ```

   Example: a 600 ms test that turns 72° suggests **750 ms** for a 90° right turn.
6. Test the suggested time again, then repeat the process for left turns.
7. Use **Copy applied rotation settings for Arduino**, paste the shown assignments in `setup()` immediately before `xTaskCreatePinnedToCore(...)`, and upload again to make the values survive restart.

Changing rotation power, motor trim, motor inversion, load, battery condition, or surface grip may require recalibration. Exact turn angles need heading feedback such as a gyro/IMU; a timed motor command cannot measure its own angle.

---

## GPS navigation

The console can save a home point, accept latitude/longitude destinations, and start experimental waypoint navigation.

For navigation to begin, the rover needs:

- A live controller connection and fresh LiDAR data.
- A location fix younger than three seconds.
- Fresh valid RMC and GGA NMEA fields with valid checksums.
- At least **four satellites** and **HDOP ≤ 2.5**.

GPS course is course-over-ground, not a stationary compass heading. The rover may move forward briefly to establish its heading. If it cannot acquire a fresh usable course, it stops and disarms. Test GPS navigation only in a clear outdoor area.

---

## First-drive checklist

1. Raise the wheels and verify that the rover is stopped before you arm it.
2. Test Manual mode at low power: forward, reverse, left rotation, and right rotation.
3. If a side is reversed, disarm, open **Console → Vehicle calibration**, invert that motor, and retest with the wheels raised.
4. Test **Manual + LiDAR** with a target in front. Confirm that forward blocks at the configured stop distance and recovers only after the resume distance.
5. Check that release, browser/tab switch, Wi-Fi loss, and emergency stop all stop the rover.
6. Run autonomous modes only at low speed in an open area. The single front beam cannot detect sides, rear obstacles, transparent objects, drop-offs, or every small object.

---

## Project layout

```text
ESP32Car/
├── ESP32Car.ino   # Wi-Fi server, WebSocket transport, hardware I/O, GPS telemetry
├── Control.h       # Motor safety, LiDAR parser, autonomous state machine
└── Dashboard.h     # Embedded responsive web dashboard
tests/
├── control_test.cpp       # Portable C++ control-logic checks
└── dashboard_test.cjs     # Browser interaction and layout checks
tools/
└── preview.mjs            # Local, telemetry-free dashboard preview
```

## Local preview and verification

To preview the interface without hardware:

```sh
node tools/preview.mjs
```

Open `http://127.0.0.1:8080/`. This preview purposely has no vehicle data, so readings remain blank and drive controls are disabled. For the actual rover use `http://192.168.4.1/` while connected to its Wi-Fi.

The sketch has been compiled for **ESP32 Dev Module**. Software tests cover control safety, LiDAR parsing, live-only telemetry, rotation calibration, touch controls, responsive phone layouts, and disconnect handling. Hardware remains to be tested on the assembled rover.

---

## References

- [Arduino-ESP32 documentation](https://docs.espressif.com/projects/arduino-esp32/en/latest/)
- [Benewake TFmini-S manual](https://en.benewake.com/uploadfiles/2025/04/20250430175136263.pdf)
- [TinyGPSPlus](https://github.com/mikalhart/TinyGPSPlus)
- [arduinoWebSockets](https://github.com/Links2004/arduinoWebSockets)

<div align="center">

Built for controlled testing. Drive carefully. 🛞

</div>
