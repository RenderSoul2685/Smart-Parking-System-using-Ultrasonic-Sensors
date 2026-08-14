# Smart Parking System using Ultrasonic Sensors

A smart parking slot monitoring system developed using ESP32, HC-SR04 ultrasonic sensors, LEDs, an OLED display, and a buzzer. The project is developed using PlatformIO and simulated using Wokwi.

---

## 1. Overview

The Smart Parking System using Ultrasonic Sensors is designed to monitor the availability of parking spaces automatically.

The system uses ultrasonic sensors to detect whether a vehicle is present in each parking slot. The status of each slot is indicated using LEDs, while an OLED display provides information about the available parking spaces.

When all parking slots are occupied, the system activates a buzzer to indicate that the parking area is full. The ESP32 also provides a simple web interface that allows the parking status to be monitored from a phone or laptop connected to the same network.

The complete system is developed and tested using the Wokwi simulator with PlatformIO.

---

## 2. Objectives

The main objectives of this project are:

1. To automatically detect the occupancy status of parking spaces.
2. To monitor multiple parking slots using ultrasonic sensors.
3. To provide visual indication of the status of each parking slot.
4. To display the number of available parking slots on an OLED display.
5. To provide an alert when all parking slots are occupied.
6. To provide a web interface for monitoring parking status.
7. To test the complete system using the Wokwi simulation environment.

---

## 3. Features

* Monitoring of four parking slots using ultrasonic sensors.
* Individual status indication for each parking slot.
* Green LED indication for available parking slots.
* Red LED indication for occupied parking slots.
* OLED display for parking status and available-slot information.
* Buzzer alert when all parking slots are occupied.
* Web interface for monitoring parking status.
* Averaging of sensor readings to reduce false detections.
* Wokwi-based simulation.
* PlatformIO-based project development.

---

## 4. Hardware Components

| Component                 | Quantity | Purpose                                 |
| ------------------------- | -------: | --------------------------------------- |
| ESP32                     |        1 | Main microcontroller                    |
| HC-SR04 Ultrasonic Sensor |        4 | Vehicle detection                       |
| Green LED                 |        4 | Indicates an available slot             |
| Red LED                   |        4 | Indicates an occupied slot              |
| OLED Display              |        1 | Displays parking information            |
| Buzzer                    |        1 | Indicates that the parking area is full |

The exact circuit connections and pin configuration are provided in the project circuit and simulation files.

---

## 5. Software and Development Tools

* C++
* Arduino Framework
* PlatformIO
* Wokwi
* Visual Studio Code
* Git and GitHub

---

## 6. Project Structure

```text
Smart-Parking-Ultrasonic-Embedded-System/
│
├── arduino_code/          # Arduino reference code
├── circuit_diagram/       # Circuit diagrams and wiring information
├── data/                  # Project data
├── docs/                  # Project documentation
├── outputs/               # Generated project outputs
├── reports/               # Project reports
├── screenshots/           # Simulation and project screenshots
├── simulation/            # Simulation-related files
├── src/                   # Main ESP32 source code
├── test_cases/            # Test cases and testing information
│
├── .gitignore             # Git ignore configuration
├── compile_commands.json  # Compilation information
├── diagram.json           # Wokwi circuit configuration
├── platformio.ini         # PlatformIO configuration
├── README.md              # Project documentation
├── wokwi.toml             # Wokwi project configuration
└── LICENSE                # MIT License
```

---

## 7. Working Principle

The system operates through the following process:

### 7.1 Vehicle Detection

Each parking slot is monitored using an HC-SR04 ultrasonic sensor.

The sensor measures the distance between the sensor and an object. When a vehicle is detected within the configured detection range, the corresponding parking slot is considered occupied.

### 7.2 Parking Slot Indication

Each parking slot has two LED indicators:

| LED   | Status                    |
| ----- | ------------------------- |
| Green | Parking slot is available |
| Red   | Parking slot is occupied  |

This provides a simple visual indication of the current parking status.

### 7.3 OLED Display

The OLED display provides information about the parking area, including the number of available slots and the status of the parking slots.

### 7.4 Full Parking Alert

When all four parking slots are occupied, the buzzer is activated to indicate that the parking area is full.

### 7.5 Web Monitoring

The ESP32 provides a simple web interface that allows users to view the current parking status from a phone or laptop connected to the same network.

### 7.6 Sensor Reading Averaging

Multiple ultrasonic sensor readings are averaged to reduce the effect of unstable measurements and minimize false detections.

---

## 8. System Architecture

The basic operation of the system can be represented as follows:

```text
        HC-SR04 Sensors
               |
               v
        +--------------+
        |     ESP32    |
        |              |
        | Data         |
        | Processing   |
        +--------------+
          |    |    |    |
          |    |    |    |
          v    v    v    v
        LEDs  OLED Buzzer Web Interface
```

The ESP32 receives data from the ultrasonic sensors, processes the parking-slot status, and updates the output devices and web interface.

---

## 9. Parking Status

The system monitors four parking slots:

```text
Slot 1 -> Available / Occupied
Slot 2 -> Available / Occupied
Slot 3 -> Available / Occupied
Slot 4 -> Available / Occupied
```

The total number of available parking spaces is determined from the current status of all four slots.

---

## 10. LED Indication

The LED indicators provide the status of individual parking slots.

| LED Status | Meaning                   |
| ---------- | ------------------------- |
| Green      | Parking slot is available |
| Red        | Parking slot is occupied  |

---

## 11. Buzzer Operation

The buzzer functions as an alert mechanism.

When all four parking slots are occupied, the system identifies the parking area as full and activates the buzzer.

```text
All four slots occupied
          |
          v
   Parking area full
          |
          v
      Buzzer ON
```

---

## 12. Web Interface

The ESP32 hosts a simple web page that displays the current parking status.

The web interface can be accessed from a phone or laptop connected to the same network as the ESP32.

The interface provides a convenient way to monitor parking availability without directly observing the parking area.

---

## 13. Wokwi Simulation

The project is designed and tested using the Wokwi simulation environment.

The primary Wokwi configuration files are:

```text
diagram.json
wokwi.toml
```

The simulation allows the behavior of the ESP32, ultrasonic sensors, LEDs, OLED display, and buzzer to be tested without physical hardware.

---

## 14. PlatformIO Configuration

The project uses PlatformIO for development and project management.

The main configuration file is:

```text
platformio.ini
```

The primary application source code is maintained in:

```text
src/
```

Arduino reference code is maintained in:

```text
arduino_code/
```

---

## 15. Testing

Testing information is maintained in the `test_cases/` directory.

The following conditions can be used to verify system operation:

| Test Condition              | Expected Result                                  |
| --------------------------- | ------------------------------------------------ |
| All slots are free          | All slots indicate available                     |
| One slot is occupied        | The corresponding slot indicates occupied        |
| Multiple slots are occupied | Each occupied slot is indicated correctly        |
| All slots are occupied      | Buzzer indicates that the parking area is full   |
| Sensor readings fluctuate   | Averaging reduces false detection                |
| Parking status changes      | OLED, LEDs, and web interface update accordingly |

---

## 16. Important Project Files

### `src/`

Contains the main ESP32 application source code.

### `arduino_code/`

Contains the Arduino reference code.

### `diagram.json`

Contains the Wokwi circuit configuration.

### `wokwi.toml`

Contains Wokwi project configuration.

### `platformio.ini`

Contains PlatformIO project configuration.

### `circuit_diagram/`

Contains circuit diagrams and wiring documentation.

### `screenshots/`

Contains screenshots of the project and simulation.

### `test_cases/`

Contains testing information and test cases.

### `reports/`

Contains project reports and related documentation.

---

## 17. How to Run the Project

### Using Wokwi

1. Open the project in the Wokwi simulator.
2. Load the circuit configuration from `diagram.json`.
3. Start the simulation.
4. Observe the ultrasonic sensor readings and parking-slot indicators.
5. Check the OLED display.
6. Test the buzzer when all parking slots are occupied.
7. Check the web monitoring functionality.

### Using PlatformIO

1. Open the project in Visual Studio Code.
2. Install PlatformIO if it is not already installed.
3. Open the project directory.
4. Verify the configuration in `platformio.ini`.
5. Build the project.
6. Upload the firmware to an ESP32 board when using physical hardware.

---

## 18. Project Documentation

Project documentation and supporting files are organized into the following directories:

```text
docs/
reports/
screenshots/
outputs/
circuit_diagram/
test_cases/
simulation/
```

This organization separates the source code, documentation, simulation files, testing information, and project outputs.

---

## 19. Future Enhancements

Possible future improvements include:

* Increasing the number of monitored parking slots.
* Developing a dedicated mobile application.
* Adding cloud-based parking monitoring.
* Maintaining parking records using a database.
* Adding parking-space reservation functionality.
* Implementing real-time notifications.
* Integrating the system with physical parking infrastructure.
* Adding additional sensors for improved vehicle detection.

---

## 20. Applications

The system can be adapted for use in:

* Shopping malls
* Educational institutions
* Office buildings
* Apartment complexes
* Hospitals
* Public parking areas
* Smart-city parking systems

---

## 21. Project Information

| Parameter               | Details                                       |
| ----------------------- | --------------------------------------------- |
| Project Name            | Smart Parking System using Ultrasonic Sensors |
| Microcontroller         | ESP32                                         |
| Sensors                 | HC-SR04 Ultrasonic Sensors                    |
| Programming Language    | C++                                           |
| Development Framework   | Arduino Framework                             |
| Development Environment | PlatformIO                                    |
| Simulation Platform     | Wokwi                                         |
| Repository              | GitHub                                        |
| License                 | MIT License                                   |

---

## 22. License

This project is licensed under the MIT License.

See the `LICENSE` file for the complete license text.

---

## 23. Conclusion

The Smart Parking System using Ultrasonic Sensors demonstrates an ESP32-based approach to automated parking-space monitoring.

The system combines ultrasonic vehicle detection, LED indicators, an OLED display, a buzzer, and web-based monitoring to provide information about parking-space availability.

The project is developed using PlatformIO and tested using Wokwi, providing a complete simulation-based environment for development and verification.
