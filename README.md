# IoT Smart Environment Monitoring System

## Project Overview

An ESP32-based Internet of Things (IoT) system designed to monitor environmental temperature and humidity in real time.

The system displays sensor readings on an OLED screen, activates an LED warning when the temperature reaches 30°C, and uploads environmental data to the ThingSpeak cloud platform through Wi-Fi.

This project was developed as part of my Computer Systems Engineering portfolio at Tshwane University of Technology (TUT), in preparation for Work-Integrated Learning (WIL).

## Project Objectives

- Develop an embedded environmental monitoring system.
- Integrate sensors and output devices with an ESP32.
- Implement real-time temperature and humidity monitoring.
- Establish wireless network connectivity.
- Implement cloud-based data monitoring.
- Test and document system functionality.

## Technologies Used

- ESP32 Microcontroller
- C++ / Arduino
- Wokwi Simulator
- ThingSpeak IoT Platform
- HTTP Communication
- Wi-Fi
- I2C Communication
- Visual Studio Code
- GitHub

## Hardware Components

| Component | Function |
|---|---|
| ESP32 | Main processing and control unit |
| DHT22 | Temperature and humidity measurement |
| SSD1306 OLED | Local display of sensor readings |
| Red LED | High-temperature warning |
| 220 Ohm Resistor | LED current limiting |

## Pin Configuration

| Component | Pin | ESP32 Connection |
|---|---|---|
| DHT22 | VCC | 3.3V |
| DHT22 | DATA | GPIO 15 |
| DHT22 | GND | GND |
| OLED | VCC | 3.3V |
| OLED | SDA | GPIO 21 |
| OLED | SCL | GPIO 22 |
| OLED | GND | GND |
| LED | Anode through resistor | GPIO 18 |
| LED | Cathode | GND |

## System Architecture

```mermaid
flowchart TD
    A[DHT22 Sensor] --> B[ESP32 Microcontroller]
    B --> C[OLED Display]
    B --> D[LED Warning System]
    B --> E[Wi-Fi Connection]
    E --> F[ThingSpeak Cloud]
    F --> G[Monitoring Dashboard]
```

## System Functionality

1. The DHT22 measures temperature and humidity.
2. The ESP32 processes the sensor readings.
3. The OLED displays the environmental conditions.
4. The LED activates when the temperature reaches or exceeds 30°C.
5. The ESP32 connects to Wi-Fi.
6. Sensor readings are uploaded to ThingSpeak every 20 seconds.
7. The cloud dashboard displays historical environmental data.

## ThingSpeak Configuration

| Field | Parameter |
|---|---|
| Field 1 | Temperature |
| Field 2 | Humidity |
| Field 3 | Alert Status |

Alert status:

- 0 = Normal temperature
- 1 = High-temperature warning

## Project Screenshots

### Circuit Design

![ESP32 Circuit](screenshots/circuit.png.jpeg)

### Normal Operating Conditions

![Normal Status](screenshots/normal-status.png.jpeg)

### High-Temperature Warning

![Temperature Warning](screenshots/temperature-warning.png.jpeg)

### ThingSpeak Cloud Dashboard

![ThingSpeak Dashboard](screenshots/thingspeak-dashboard.png.jpeg)

### Serial Monitor

![Serial Monitor](screenshots/erial-monitor.png.jpeg)

## Testing Results

| Test | Expected Result | Status |
|---|---|---|
| Sensor readings | Temperature and humidity detected | Passed |
| OLED display | Sensor readings displayed | Passed |
| Normal temperature | LED off | Passed |
| High temperature | LED on | Passed |
| Wi-Fi connection | Network connection established | Passed |
| Cloud integration | Data uploaded to ThingSpeak | Passed |
| Alert status | Changes between 0 and 1 | Passed |

## How to Run the Project

1. Open Wokwi and create an ESP32 project.
2. Copy the contents of sketch.ino.
3. Copy the circuit configuration from diagram.json.
4. Install the libraries listed in Libraries.txt.
5. Create a ThingSpeak channel with three fields.
6. Replace the API key placeholder with your own Write API Key.
7. Start the simulation.
8. Adjust the DHT22 sensor values and observe the results.

## Engineering Skills Demonstrated

- Embedded systems programming
- Microcontroller interfacing
- Sensor integration
- Digital output control
- I2C communication
- Wireless networking
- IoT cloud integration
- System testing and troubleshooting
- Technical documentation
- Git version control

## Project Limitations

- The system was developed and tested using simulated hardware.
- Physical hardware validation has not yet been performed.
- Cloud monitoring requires an internet connection.
- Direct access to the ESP32 web server is limited by the Wokwi public gateway.

## Future Improvements

- Implement MQTT communication.
- Add configurable temperature thresholds.
- Add additional environmental sensors.
- Implement automatic Wi-Fi reconnection.
- Develop a physical hardware prototype.
- Improve communication security using HTTPS.

## Author

Computer Systems Engineering Student

Tshwane University of Technology (TUT)

GitHub: https://github.com/machete-engineering

## License

This project is licensed under the MIT License.
