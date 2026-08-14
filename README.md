# Smart Parking System using Ultrasonic Sensors

A parking slot monitoring system built on ESP32, simulated in Wokwi and developed using PlatformIO.

---

## Overview

This is a smart parking system for a 4-slot parking lot. Each slot has an HC-SR04 ultrasonic sensor that checks if a car is parked there. LEDs show whether a slot is free or occupied, an OLED screen shows how many slots are free, and a buzzer goes off when the lot is completely full. The ESP32 also runs a small web page so the parking status can be checked from a phone or laptop on the same network.

I built and tested this entirely in the Wokwi simulator using PlatformIO.

---

## Features

- Monitors 4 parking slots continuously using ultrasonic sensors
- Green/Red LED for each slot (green = free, red = occupied)
- OLED display shows free slot count and status of each slot
- Buzzer sounds when all slots are occupied
- Simple web page shows live parking status
- Sensor readings are averaged to avoid false triggers

---

## Project Structure

```
Smart-Parking-Ultrasonic-Embedded-System/
├── .pio/                        # PlatformIO build artifacts (auto-generated)
├── .vscode/                     # VS Code workspace settings
├── arduino_code/                # Reference Arduino sketches
├── circuit_diagram/             # Wiring diagrams and schematics
├── data/                        # Raw sensor data or test logs
├── docs/                        # Documentation and notes
├── outputs/                     # Compiled outputs and binaries
├── reports/                     # Project reports and write-ups
├── screenshots/                 # Wokwi simulation screenshots
├── simulation/                  # Wokwi simulation files
├── src/                         # Main PlatformIO source code
│   └── main.cpp                 # Core application logic
├── test_cases/                  # Test scripts and test documentation
├── .gitignore                   # Git ignore rules
├── compile_commands.json        # Compilation database (auto-generated)
├── diagram.json                 # Wokwi circuit diagram
├── platformio.ini               # PlatformIO project configuration
├── README.md                    # Project documentation
└── wokwi.toml                   # Wokwi simulator configuration
---
---

## Pin Connections

### Sensors and Display (I2C)

| Component | Pin | ESP32 Pin |
|---|---|---|
| OLED Display | SDA / SCL | GPIO 21 / GPIO 22 |
| Sensor - Slot 1 | TRIG / ECHO | GPIO 5 / GPIO 17 |
| Sensor - Slot 2 | TRIG / ECHO | GPIO 16 / GPIO 4 |
| Sensor - Slot 3 | TRIG / ECHO | GPIO 27 / GPIO 26 |
| Sensor - Slot 4 | TRIG / ECHO | GPIO 25 / GPIO 33 |

### LEDs and Buzzer

| Component | ESP32 Pin |
|---|---|
| Buzzer | GPIO 19 |
| Slot 1 LEDs (Green / Red) | GPIO 12 / GPIO 2 |
| Slot 2 LEDs (Green / Red) | GPIO 14 / GPIO 13 |
| Slot 3 LEDs (Green / Red) | GPIO 32 / GPIO 23 |
| Slot 4 LEDs (Green / Red) | GPIO 15 / GPIO 0 |

All LEDs are connected with a 220Ω resistor.

---

## Setup

1. Install VS Code (or Antigravity IDE) with the PlatformIO extension.
2. Install the Wokwi Simulator extension.
3. Open the project folder. PlatformIO will download the required libraries:
   - adafruit/Adafruit SSD1306
   - adafruit/Adafruit GFX Library
4. Build the project:
```bash
   pio run
```

---

## Running the Simulation

1. Make sure the build was successful (`.pio/build/esp32dev/firmware.bin` should exist).
2. Open the `diagram.json` file at the root of the project.
3. Click Play, or press F1 and select "Wokwi: Start Simulator".
4. Once it's running:
   - Click on a sensor and drag its slider.
   - Move it below 35 cm to simulate a car parking.
   - The matching LED turns red, the OLED count drops, and the buzzer beeps once all 4 slots are full.
   - Move the sensor back out to free up the slot again.

### Web Page

When the simulation starts, Wokwi connects to a virtual WiFi network. The IP address is printed in the serial console. Open that IP in a browser to see the live parking status.

---

## Testing

Test cases and results are documented in `test_cases/test_cases.md`. Screenshots from testing are saved in `screenshots/`.

---

## License

This project is licensed under the MIT License.

---

## Author

Kishan GK



