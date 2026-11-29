# DIY Weather Station Kit (Arduino Nano + DHT11 + OLED)

A portable, microcontroller-based environmental monitoring system built on a solderless breadboard. This project reads live ambient temperature, relative humidity, and calculated heat index metrics using a **DHT11 sensor** and displays them in real time on a **0.96" I2C OLED display**.

*Hardware Reference: E IDEA Robotics DIY Educational Hardware Kit*

---

## 📌 Project Overview

Most smartphone weather apps pull data from distant regional weather stations, which fails to capture actual micro-climate conditions inside a room, laboratory, server closet, or greenhouse. At the same time, commercial environmental data loggers are expensive and closed-source.

This project solves both problems by providing a low-cost, standalone, battery-powered weather monitor that gives instant local telemetry while serving as a practical hands-on introduction to embedded systems, sensor interfacing, and I2C communication.

### Key Features
* **Real-Time Telemetry:** Continuously samples ambient temperature ($0\text{--}50^\circ\text{C}$) and relative humidity ($20\text{--}90\%$).
* **Heat Index Calculation:** Computes the perceived "feels-like" temperature directly on the microcontroller.
* **Standalone OLED Readout:** High-contrast $128 \times 64$ display requires no external PC or serial monitor.
* **Portable & Solder-Free:** Powered by a 9V battery and assembled on a 400-point breadboard for rapid prototyping.

---

## 🛠️ Hardware Components

| Component | Specification | Role in Circuit |
| :--- | :--- | :--- |
| **Arduino Nano** | ATmega328P Microcontroller | Central processing unit; reads sensor data and drives the OLED |
| **DHT11 Sensor** | Digital Temp & Humidity | Measures ambient temperature and relative humidity |
| **OLED Display** | 0.96" I2C ($128 \times 64$ px) | Displays live temperature, humidity, and heat index |
| **Breadboard** | 400-Point Solderless | Mounts all components cleanly without soldering |
| **9V Battery & Snap** | DC Power Source | Supplies portable power to the Arduino `VIN` pin |
| **Jumper Wires** | Male-to-Male / Female Dupont | Routes power, ground, 1-wire data, and I2C lines |

---

## 🔌 Circuit Wiring & Pin Mapping

### 1. DHT11 Sensor to Arduino Nano
| DHT11 Pin | Arduino Nano Pin | Notes |
| :--- | :--- | :--- |
| `VCC` (+) | `5V` | Power supply |
| `GND` (-) | `GND` | Common ground |
| `DATA` | `D2` | 1-Wire digital signal |

### 2. 0.96" I2C OLED Display to Arduino Nano
| OLED Pin | Arduino Nano Pin | Notes |
| :--- | :--- | :--- |
| `VCC` | `5V` (or `3.3V`) | Power supply |
| `GND` | `GND` | Common ground |
| `SDA` | `A4` | I2C Data line |
| `SCL` | `A5` | I2C Clock line |

### 3. Power Input
* **9V Battery (+)** $\rightarrow$ Arduino `VIN`
* **9V Battery (-)** $\rightarrow$ Arduino `GND`

---

## 💻 Software & Dependencies

To compile and upload the firmware to the Arduino Nano, install the **Arduino IDE** along with the following libraries via the Library Manager (`Sketch > Include Library > Manage Libraries`):

1. **DHT sensor library** by Adafruit
2. **Adafruit Unified Sensor** by Adafruit
3. **Adafruit SSD1306** by Adafruit
4. **Adafruit GFX Library** by Adafruit

---

## 🚀 Getting Started

1. **Assemble the Hardware:** Mount the Arduino Nano, DHT11 sensor, and OLED module onto the breadboard and wire them according to the pin mapping table above.
2. **Connect to PC:** Plug the Arduino Nano into your computer using a Mini-USB cable.
3. **Configure Arduino IDE:**
   * Select **Board:** `Tools > Board > Arduino AVR Boards > Arduino Nano`
   * Select **Processor:** `Tools > Processor > ATmega328P` (or `ATmega328P (Old Bootloader)` for clone boards)
   * Select your active **Port** under `Tools > Port`
4. **Upload Code:** Open the `.ino` sketch from this repository and click **Upload**.
5. **Run Standalone:** Disconnect the USB cable and attach the 9V battery snap to run the weather station anywhere.

---

## 🔮 Future Scope & Upgrades

* **IoT Cloud Dashboard:** Replace the Arduino Nano with an **ESP8266** or **ESP32** to stream live data to Blynk, ThingSpeak, or a custom web dashboard.
* **Barometric Pressure:** Add a **BMP280** sensor to measure atmospheric pressure and estimate altitude.
* **Threshold Alerts:** Integrate a piezo buzzer or relay to trigger alarms/fans when temperature or humidity crosses safe limits.
* **Offline Data Logging:** Attach a MicroSD card module to record historical weather logs in `.csv` format.