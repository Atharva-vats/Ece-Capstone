# SmartSense Counter: Bidirectional Up-Down Visitor Counting System

An **ESP32-based real-time occupancy tracking prototype** using dual Infrared (IR) obstacle sensors, an I2C OLED display, and an active piezo buzzer for accurate entry/exit detection and capacity alerts.

---

## 📌 Project Overview

Manual headcounting is prone to human error, while camera-based analytics raise privacy concerns and require expensive hardware. **SmartSense Counter** provides a low-cost, privacy-preserving, offline embedded solution for classrooms, laboratories, offices, and commercial halls.

### Key Features
* **Bidirectional Direction Detection:** Uses a sequential pair of IR obstacle sensors (Entry & Exit) to distinguish between people entering and leaving.
* **Real-Time Visual Telemetry:** Displays live **Entry Count (`IN`)**, **Exit Count (`OUT`)**, **Net Room Occupancy (`TOTAL`)**, and system status on a 0.96-inch I2C OLED display.
* **Audible Event & Capacity Feedback:** Emits a short confirmation beep on each valid count and a rapid warning alert when room occupancy reaches maximum capacity.
* **Zero-Underflow & False-Trigger Protection:** Prevents negative occupancy counts (`Total < 0`) and ignores incomplete/partial sensor triggers via non-blocking timeout logic.
* **Privacy-Preserving & Offline:** Collects zero visual or personal data and operates independently without internet connectivity.

---

## 🛠️ Hardware Architecture & Pin Configuration

The prototype is powered via a regulated 3.3V/5V supply on the ESP32 development board with a shared Ground (`GND`) rail.

| Component | ESP32 Pin | Signal / Mode | Functional Role |
| :--- | :--- | :--- | :--- |
| **IR Obstacle Sensor 1 (Entry)** | `GPIO 25` (`D25`) | Digital Input | Outer doorway sensor; detects incoming object (`LOW` = Obstacle, `HIGH` = Clear) |
| **IR Obstacle Sensor 2 (Exit)** | `GPIO 26` (`D26`) | Digital Input | Inner doorway sensor; paired with Sensor 1 to determine entry vs. exit sequence |
| **0.96" I2C OLED Display (SSD1306)** | `GPIO 21` (`SDA`)<br>`GPIO 22` (`SCL`) | I2C Bus (`0x3C`) | Displays live Entry, Exit, Total Inside occupancy, and threshold warnings |
| **Active Piezo Buzzer** | `GPIO 27` (`D27`) | Digital Output / PWM | Short confirmation beep per count; rapid warning tone at max capacity |
| **Power & Jumper Wires** | `3V3` / `VIN` / `GND` | DC Power | Common 3.3V power and ground distribution across modules |

---

## ⚙️ System Working & State Logic

The two IR obstacle sensors are mounted sequentially along the doorway frame so a person interrupts one beam before the other. The ESP32 runs a non-blocking state machine with a transition timeout window:

| Operating State | Sensor Trigger Sequence | Counter & Buzzer Response | OLED Screen Output |
| :--- | :--- | :--- | :--- |
| **Idle / Standby** | `IR Sensor 1 = HIGH`, `IR Sensor 2 = HIGH` | Count unchanged; Buzzer `OFF` | Shows current `IN`, `OUT`, and `TOTAL` count |
| **Person Entering (Count Up)** | `IR Sensor 1` triggers (`LOW`) first, followed by `IR Sensor 2` (`LOW`) | $Total = Total + 1$; 1 short confirmation beep | Updates `IN` & `TOTAL`; shows `Status: ENTRY (+1)` |
| **Person Exiting (Count Down)** | `IR Sensor 2` triggers (`LOW`) first, followed by `IR Sensor 1` (`LOW`) | If $Total > 0$, $Total = Total - 1$; 1 short confirmation beep | Updates `OUT` & `TOTAL`; shows `Status: EXIT (-1)` |
| **Partial / False Trigger** | Only one sensor triggers and clears before timeout expires | State resets automatically; count unchanged | Remains at previous valid occupancy count |
| **Capacity Limit Alert** | $Total \ge Max\_Capacity$ | Buzzer sounds rapid alert tone | Displays `ALERT: ROOM FULL` banner |

---

## 🔧 Calibration & Testing Notes

* **IR Detection Range Tuning:** Adjust the onboard potentiometers on both IR modules to match the doorway width while avoiding false reflections from opposite walls or ambient light.
* **Debounce & Timeout Filtering:** Software debounce delays and sequential timeout windows prevent double-counting from swinging arms or brief pauses at the threshold.
* **I2C Address Verification:** Ensure the SSD1306 OLED module is configured at address `0x3C` for instantaneous display updates alongside sensor polling.

---

## 🚀 Future Scope

* **Smart Energy Automation:** Interface a relay module with the ESP32 to automatically turn lights, fans, and HVAC ON when $Total \ge 1$ and OFF when empty ($Total = 0$).
* **IoT Cloud & Mobile Telemetry:** Leverage the ESP32's built-in Wi-Fi to stream occupancy data to a web dashboard, mobile app, or MQTT broker.
* **Multi-Door Synchronization:** Link multiple ESP32 nodes across rooms with multiple entrances/exits for unified building headcount tracking.

---

## 👥 Project Team

* **Atharva Vats**
* **Lakshya Shukla**
* **Mritunjay Mishra**
* **Brijesh Chaurasiya**

**Institution:** K.R. Mangalam University (Section A - P2)  
**Date:** December 2026