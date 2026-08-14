# Smart Parking Ultrasonic Embedded System

An IoT-enabled smart parking slot monitoring and automatic barrier control system implemented using the ESP32 microcontroller, Wokwi Simulator, and PlatformIO.

## Overview
This project implements a complete smart parking management system. It monitors four parking bays using HC-SR04 ultrasonic sensors. Local visual indicators (dual Green/Red LEDs) and an SSD1306 OLED screen provide immediate feedback to drivers. An active buzzer alerts drivers when all spots are occupied, and a servo motor operates the entrance gate barrier. Additionally, the ESP32 operates as a web server, hosting a real-time web portal accessible via any local web browser.

---

## Features
- **Real-Time Bay Monitoring**: Continuous measurement of 4 individual parking bays.
- **Visual Feedback**: A pair of LEDs (Green for Free, Red for Occupied) per bay, and a 128x64 OLED displaying availability count and state.
- **Embedded Web Server**: A lightweight web page served on port 80 with auto-refreshes every 3 seconds to monitor slot occupancy from remote devices.
- **Automated Barrier Control**: Gate opening simulation with a Servo motor (rotates to 90 degrees on entry if parking is available).
- **Audio Capacity Alarm**: Sound alert from a buzzer when parking is completely full.
- **Debounced Sensor Input**: Signal processing to avoid false occupancy triggers from temporary obstructions or sensor reading noise.

---

## Folder Structure
The repository is organized as follows:
```
Smart-Parking-Ultrasonic-Embedded-System/
├── platformio.ini               # PlatformIO Project Configuration
├── wokwi.toml                   # Wokwi VS Code Simulator settings (root)
├── diagram.json                 # Wokwi circuit diagram definitions (root)
├── src/
│   └── main.cpp                 # Main C++ source code (PlatformIO)
├── arduino_code/
│   └── smart_parking.ino        # Identical Arduino IDE source sketch
├── simulation/
│   ├── diagram.json             # Reference copy of the circuit diagram
│   └── wokwi.toml               # Reference copy of simulation settings
├── circuit_diagram/             # Contains circuit schematic diagrams
├── data/                        # Directory for project data assets
├── test_cases/
│   └── test_cases.md            # Markdown test cases and results matrix
├── outputs/                     # Build logs and compiler outputs
├── screenshots/                 # Captured simulation screenshots
├── reports/
│   └── project_report.md        # Technical project documentation report
├── docs/                        # Project user manuals or guides
├── README.md                    # Project overview and instructions
└── .gitignore                   # Project git ignore list
```

---

## Pin Connections

### 1. Sensors and OLED (I2C)
- **OLED SSD1306**: SDA ──► ESP32 GPIO 21, SCL ──► ESP32 GPIO 22, VCC ──► 3.3V, GND ──► GND.1
- **Ultrasonic 1 (Slot 1)**: TRIG ──► GPIO 5, ECHO ──► GPIO 17, VCC ──► 5V, GND ──► GND.2
- **Ultrasonic 2 (Slot 2)**: TRIG ──► GPIO 16, ECHO ──► GPIO 4, VCC ──► 5V, GND ──► GND.2
- **Ultrasonic 3 (Slot 3)**: TRIG ──► GPIO 27, ECHO ──► GPIO 26, VCC ──► 5V, GND ──► GND.3
- **Ultrasonic 4 (Slot 4)**: TRIG ──► GPIO 25, ECHO ──► GPIO 33, VCC ──► 5V, GND ──► GND.3

### 2. Actuators and Indicators
- **Gate Servo**: PWM Control ──► GPIO 18, V+ ──► 5V, GND ──► GND.1
- **Alert Buzzer**: Signal (+) ──► GPIO 19, GND (-) ──► GND.2
- **Slot 1 LEDs**: Green ──► GPIO 12, Red ──► GPIO 2 (both via 220Ω resistors)
- **Slot 2 LEDs**: Green ──► GPIO 14, Red ──► GPIO 13 (both via 220Ω resistors)
- **Slot 3 LEDs**: Green ──► GPIO 32, Red ──► GPIO 23 (both via 220Ω resistors)
- **Slot 4 LEDs**: Green ──► GPIO 15, Red ──► GPIO 0 (both via 220Ω resistors)

---

## Prerequisites & Installation

To compile and run the project locally, install the following:
1. **VS Code** with the **PlatformIO IDE** extension.
2. **Wokwi Simulator** extension for VS Code.

### Compilation steps:
1. Open the folder `Smart-Parking-Ultrasonic-Embedded-System/` in VS Code.
2. PlatformIO will automatically configure the project and fetch the required library dependencies:
   - `adafruit/Adafruit SSD1306`
   - `adafruit/Adafruit GFX Library`
3. Click the PlatformIO **Build** checkmark on the bottom status bar, or run in the terminal:
   ```bash
   pio run
   ```

---

## Simulation Setup

### Running in Wokwi (VS Code Extension):
1. Ensure the project builds successfully (`.pio/build/esp32dev/firmware.bin` exists).
2. Open [diagram.json](file:///d:/Project1/Smart-Parking-Ultrasonic-Embedded-System/diagram.json) in VS Code.
3. Click the "Play" button or press `F1` and select `Wokwi: Start Simulator`.
4. While the simulation is running:
   - Click on any **HC-SR04** sensor and drag the slider to simulate parking a vehicle.
   - Adjust the distance below **35 cm** to simulate slot occupancy.
   - Observe the LED indicator toggle, the OLED display refresh, and the gate barrier servo react.

### Web Server Demonstration:
1. When running the simulator, Wokwi spins up a virtual WiFi connection.
2. Connect to the virtual WiFi AP (or note the IP outputted in the Wokwi terminal/serial console).
3. Access the IP address in your browser to view the HTML parking dashboard.

---

## License
This project is licensed under the MIT License. Feel free to modify and distribute it.

---

## Author
Created by **Antigravity AI**, pairs-programmed and finalized in collaboration with the **User**.
