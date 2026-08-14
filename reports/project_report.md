# Project Report: Smart Parking Ultrasonic Embedded System

## Abstract
Modern urban environments suffer from chronic traffic congestion, a significant portion of which is caused by drivers searching for vacant parking spaces. This report describes the design and implementation of an IoT-enabled **Smart Parking Ultrasonic Embedded System** built on the ESP32 microcontroller platform. The system utilizes four ultrasonic distance sensors (HC-SR04) to monitor slot occupancy in real time, visual status indicators (dual LED pairs), an OLED character display for on-site motorist notification, an active buzzer for parking-full alerts, and a servo motor to actuate a physical entry barrier. The device hosts an embedded HTTP web server allowing remote clients to monitor parking slot occupancy status dynamically over WiFi. Testing in a simulated Wokwi environment demonstrates stable debounced sensor readings, reliable physical barrier operation, and zero latency in remote web access.

---

## Introduction
The rapid growth of the automotive industry and urban population densities has made parking management a critical challenge in smart cities. Conventional parking structures rely on manual checking or high-latency camera systems, leading to inefficiency, fuel waste, and increased carbon footprint. 

The **Smart Parking Ultrasonic Embedded System** addresses this problem by integrating low-cost ultrasonic ranging sensors with the high-performance ESP32 microcontroller. By combining local visual indications, physical access gate controls, and real-time network connectivity, this embedded system provides an end-to-end automated parking solution for parking facilities, private garages, and commercial plazas.

---

## Problem Statement
Finding parking spaces in congested metropolitan districts leads to:
1. **Time and Fuel Wastage**: Drivers spend an average of 8-15 minutes looking for a parking spot.
2. **Environmental Pollution**: Vehicles idling while searching for parking contribute significantly to greenhouse gas emissions.
3. **Congestion**: Cruising for parking accounts for up to 30% of urban traffic congestion.
4. **Poor Spatial Efficiency**: Drivers are unaware of empty slots in other sections of the facility, leaving spaces underutilized while other sections are overloaded.

There is a clear need for a low-cost, real-time, network-connected system that can accurately detect occupancy, display availability at the entry gate, and report data to a web browser.

---

## Objectives
1. **Real-time Detection**: Implement highly accurate distance measurements to determine vehicle presence in multiple slots.
2. **Local User Feedback**: Provide immediate local status updates via status LEDs (Green for Free, Red for Occupied) and an I2C OLED display (showing count and slot status).
3. **Physical Barrier Control**: Control a gate barrier using a servo motor, enabling automated access logic.
4. **Safety & Alerts**: Utilize an active buzzer to sound alarms when the facility is at capacity.
5. **IoT Connectivity**: Deploy a lightweight, embedded HTTP web server on the ESP32 to serve a status dashboard over a local area network (LAN).
6. **Software Debouncing & Outlier Removal**: Implement signal processing to ignore short-duration signal interruptions and reading noise.

---

## System Architecture

The hardware architecture centers on the **ESP32 DevKit C V4** microcontroller, which acts as the core CPU and processing node. It coordinates inputs from sensors and outputs to various visual, auditory, and mechanical actuators.

### Block Diagram

```mermaid
graph TD
    %% Input Nodes
    subgraph Inputs ["Sensors"]
        S1["Ultrasonic Sensor S1 (HC-SR04)"]
        S2["Ultrasonic Sensor S2 (HC-SR04)"]
        S3["Ultrasonic Sensor S3 (HC-SR04)"]
        S4["Ultrasonic Sensor S4 (HC-SR04)"]
    end

    %% Controller Node
    ESP32["ESP32 DevKit C V4 (Main MCU)"]

    %% Output Nodes
    subgraph Local_Actuators ["Local Actuators"]
        OLED["SSD1306 OLED (I2C)"]
        Buzz["Active Buzzer (GPIO19)"]
        Servo["Gate Servo (GPIO18)"]
    end

    subgraph Status_LEDs ["LED Indicators"]
        L_S1["S1 LEDs: Green(12) / Red(2)"]
        L_S2["S2 LEDs: Green(14) / Red(13)"]
        L_S3["S3 LEDs: Green(32) / Red(23)"]
        L_S4["S4 LEDs: Green(15) / Red(0)"]
    end

    subgraph IoT ["IoT Interfaces"]
        WiFi["ESP32 WiFi Station Mode"]
        WebServ["Embedded Web Server (Port 80)"]
    end

    %% Connections
    Inputs -->|TRIG / ECHO pulses| ESP32
    ESP32 -->|I2C SDA/SCL| OLED
    ESP32 -->|GPIO PWM| Servo
    ESP32 -->|GPIO State| Buzz
    ESP32 -->|GPIO Outputs| Status_LEDs
    ESP32 <-->|WiFi Connect| WiFi
    WiFi <-->|HTTP Requests/HTML| WebServ
```

---

## Circuit Design

The schematic connection details are as follows. All status LEDs are connected with a 220Ω series resistor to limit the current draw from the ESP32 GPIO pins.

| Component | Pin Name | ESP32 GPIO | Description |
| :--- | :--- | :--- | :--- |
| **OLED (SSD1306)** | VCC | 3.3V | Logic Power |
| | GND | GND.1 | Logic Ground |
| | SDA | GPIO 21 | I2C Data line |
| | SCL | GPIO 22 | I2C Clock line |
| **Servo Motor** | V+ | 5V | Motor Power (requires high current) |
| | GND | GND.1 | Motor Ground |
| | PWM | GPIO 18 | Gate Control Signal |
| **Active Buzzer** | 1 (Negative) | GND.2 | Buzzer Ground |
| | 2 (Positive) | GPIO 19 | Trigger Pin (High = sound) |
| **Sensor S1 (HC-SR04)** | VCC | 5V | Sensor Power |
| | GND | GND.2 | Ground |
| | TRIG | GPIO 5 | Trigger pulse output |
| | ECHO | GPIO 17 | Echo duration input |
| **Sensor S2 (HC-SR04)** | VCC | 5V | Sensor Power |
| | GND | GND.2 | Ground |
| | TRIG | GPIO 16 | Trigger pulse output |
| | ECHO | GPIO 4 | Echo duration input |
| **Sensor S3 (HC-SR04)** | VCC | 5V | Sensor Power |
| | GND | GND.3 | Ground |
| | TRIG | GPIO 27 | Trigger pulse output |
| | ECHO | GPIO 26 | Echo duration input |
| **Sensor S4 (HC-SR04)** | VCC | 5V | Sensor Power |
| | GND | GND.3 | Ground |
| | TRIG | GPIO 25 | Trigger pulse output |
| | ECHO | GPIO 33 | Echo duration input |
| **Slot 1 LEDs** | Green LED Anode | GPIO 12 (via resistor) | Indicator (Free) |
| | Red LED Anode | GPIO 2 (via resistor) | Indicator (Occupied) |
| **Slot 2 LEDs** | Green LED Anode | GPIO 14 (via resistor) | Indicator (Free) |
| | Red LED Anode | GPIO 13 (via resistor) | Indicator (Occupied) |
| **Slot 3 LEDs** | Green LED Anode | GPIO 32 (via resistor) | Indicator (Free) |
| | Red LED Anode | GPIO 23 (via resistor) | Indicator (Occupied) |
| **Slot 4 LEDs** | Green LED Anode | GPIO 15 (via resistor) | Indicator (Free) |
| | Red LED Anode | GPIO 0 (via resistor) | Indicator (Occupied) |

---

## Working Principle

1. **Distance Ranging**: The ESP32 triggers each HC-SR04 sensor in turn by pulsing its `TRIG` line HIGH for 10 microseconds. The sensor emits an ultrasonic burst. The time taken for the echo to return is measured by the `pulseIn` function on the `ECHO` line.
2. **Outlier Filtering**: The code collects 5 successive distance samples. To filter out measurement anomalies, it removes the minimum (min) and maximum (max) values, and averages the remaining 3 samples.
3. **Debounce Logic**: A threshold of 35.0 cm is set to determine if a slot is occupied. If a state change is detected, it is marked as `pending`. The state change is only committed if the reading remains consistent across a `DEBOUNCE_MS` window of 800ms, avoiding flashing indicators.
4. **Visual Indicators**:
   - Red LED is illuminated, and Green LED is extinguished, if a slot is occupied.
   - Green LED is illuminated, and Red LED is extinguished, if a slot is free.
5. **On-Site OLED Status**: The display renders the total vacant slots count (e.g., "Parking Slots Free 2 of 4") along with a status grid (S1: O, S2: F, etc.).
6. **IoT Web Server**: The ESP32 serves a dynamic HTML page over WiFi at port 80. The web page contains autorefresh headers (every 3 seconds) to ensure real-time remote monitoring.
7. **Gate Barrier Control**:
   - Every 5 seconds, the barrier check routine runs.
   - If there is at least one free slot, the servo barrier is opened to 90 degrees, held for 2 seconds, and closed (0 degrees) to let a vehicle pass.
   - If all slots are occupied, the active buzzer emits a double beep alarm, and the servo remains at 0 degrees.

---

## Algorithm

The firmware logic operates according to the flowchart sequence below:

```
[Start]
   │
   ▼
[Initialize I/O, OLED, I2C, Serial, WiFi Station]
   │
   ▼
[Loop Starts]
   │
   ├─► [Process HTTP Server Requests via server.handleClient()]
   │
   ├─► [For each of the 4 slots:]
   │     ├─► [Take 5 distance readings from HC-SR04]
   │     ├─► [Remove Min and Max readings; compute Average]
   │     ├─► [If Average < 35.0 cm (Occupied):]
   │     │     ├─► [Check debounce timer. If consistent for > 800ms:]
   │     │     │     └─► [Set occupied = true, Turn Red LED ON, Green LED OFF]
   │     │     └─► [Else:]
   │     │           └─► [Mark state change as pending]
   │     └─► [If Average >= 35.0 cm (Free):]
   │           ├─► [Check debounce timer. If consistent for > 800ms:]
   │           │     └─► [Set occupied = false, Turn Green LED ON, Red LED OFF]
   │           └─► [Else:]
   │                 └─► [Mark state change as pending]
   │
   ├─► [Every 800ms: Refresh OLED Display with free slot counts and grid]
   │
   └─► [Every 5 seconds: Gate logic execution]
         ├─► [If free slots count > 0:]
         │     └─► [Move Servo to 90° -> Wait 2 seconds -> Move Servo to 0°]
         └─► [If free slots count == 0:]
               └─► [Trigger Active Buzzer beep full alert (150ms ON, 200ms OFF, 150ms ON)]
```

---

## Results
In a Wokwi simulation framework:
1. **Occupancy Transitions**: Modifying the slider value of an HC-SR04 sensor immediately registers on the console log and triggers the debouncer. After 800ms, the corresponding LED indicators toggle correctly.
2. **Display Accuracy**: The SSD1306 OLED successfully updates its text display to indicate the correct number of free slots and displays "O" (Occupied) / "F" (Free) on the respective slot.
3. **Barrier Response**: When the parking lot is filled, the servo remains locked, and the buzzer produces distinct active high beep alerts. When a slot is freed, the barrier servo cycles smoothly to 90 degrees and back.
4. **Web Server Performance**: The web browser fetches the status webpage instantly. Refresh cycles are automated, showing updated status profiles as vehicles are simulated moving in and out of slots.

---

## Applications
1. **Commercial Parking Garages**: Installed at shopping malls, airport parking lots, and corporate buildings to optimize space usage.
2. **Valet Parking Systems**: Helps attendants quickly spot empty bays.
3. **Smart City Integration**: Data can be streamed to a centralized API, allowing drivers to view available spots on mobile mapping applications before arriving.
4. **Automated Private Parking Gates**: Residential parking spaces can restrict entry to unauthorized vehicles when capacity is reached.

---

## Limitations
1. **SSID Configuration**: The WiFi credentials are hardcoded into the source code, requiring compilation to modify network connection targets.
2. **Line of Sight**: Ultrasonic sensors require a clear line of sight and can yield erroneous readings if dirt, dust, or moisture blocks the transducer.
3. **Outlier Sensitivity**: If multiple sequential sensor readings are completely lost (e.g. reflection on angled surfaces), the 5-reading average can drop/jump, leading to debouncer delays.

---

## Future Scope
1. **Dynamic Captive Portal**: Implement WiFi Manager capabilities, allowing users to configure WiFi SSID and Password over an AP portal instead of hardcoding.
2. **Cloud MQTT Broker Link**: Connect to an MQTT broker (e.g., Adafruit IO, AWS IoT Core) to stream occupancy metrics for remote analytics.
3. **License Plate Recognition (LPR)**: Combine the barrier system with an ESP32-CAM to record license plates of entering and exiting vehicles.
4. **Renewable Energy Integration**: Incorporate solar panels and LiPo battery management systems for self-sustaining remote parking monitoring units.

---

## Conclusion
The Smart Parking Ultrasonic Embedded System provides a robust, real-time, low-latency solution to the parking crisis in modern environments. By combining the ESP32's WiFi server capabilities with ultrasonic ranging, a responsive user interface is made available locally and globally. The software implementation's outlier filtering and debounce logic ensure that sensor noise does not cause false alerts or mechanical failures, laying down a production-ready blueprint for next-generation automated parking infrastructure.
