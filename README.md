# Battery Management System (BMS)

## Overview
This project implements a simulated Battery Management System using an ESP32 to monitor and manage a 3-cell lithium-ion battery pack. Developed using Wokwi, the system demonstrates battery parameter monitoring, basic protection mechanisms, cell balancing logic and MQTT-based dashboard monitoring.

The project focuses on understanding how embedded systems can be used to monitor battery conditions and respond to abnormal operating conditions.

## Features
- **Cell Voltage Monitoring:** Monitors the voltage of individual cells in a 3S battery configuration.
- **Current Monitoring:** Tracks charging and discharging current.
- **Temperature Monitoring:** Uses an NTC thermistor input to monitor battery temperature.
- **State of Charge (SoC):** Estimates battery charge using a voltage-based initial value and coulomb-counting logic.
- **Protection Mechanisms:** Implements overvoltage, undervoltage, overtemperature and overcurrent checks.
- **Cell Balancing Logic:** Demonstrates passive balancing logic through simulated indicators.
- **Fault Indication:** Uses relay control and visual/audio indicators to represent fault conditions.
- **Display and Monitoring:** Displays battery information through an LCD and serial output.
- **MQTT Dashboard:** Sends monitoring data to an MQTT-based dashboard.

## Protection Thresholds

| Protection | Threshold |
|---|---:|
| Overvoltage | Above 4.20 V |
| Undervoltage | Below 3.00 V |
| Overtemperature | Above 55 °C |
| Overcurrent | Above 3 A |

These are the configured thresholds used in the simulation.

## System Workflow
1. Simulated sensor inputs provide cell voltage, current and temperature readings.
2. The ESP32 processes the readings and estimates the battery's state of charge.
3. Protection logic checks the measured values against configured limits.
4. Cell balancing logic evaluates the cell voltage conditions.
5. Battery status and fault information are provided through the display and indicators.
6. Monitoring data is published through MQTT for dashboard visualisation.

## Hardware and Software
- ESP32
- Wokwi Simulator
- Embedded C++
- LCD Display
- NTC Thermistor
- Simulated voltage and current inputs
- MQTT
- HTML, CSS and JavaScript (Dashboard)

## Repository Structure
- `sketch.ino` – Main ESP32 application.
- `bms.h` – BMS-related logic and definitions.
- `test_bms.cpp` – BMS testing code.
- `diagram.json` – Wokwi circuit configuration.
- `dashboard.html` – Monitoring dashboard.
- `libraries.txt` – Required Arduino libraries.

## Running the Project
1. Open the project in Wokwi.
2. Load the circuit configuration and ESP32 program.
3. Start the simulation.
4. Change the simulated sensor inputs to observe battery readings and protection responses.
5. Configure the MQTT dashboard connection if dashboard monitoring is required.

## Limitations
This project is a simulation-based implementation and has not been validated on a physical battery pack. It is intended for learning and demonstration, not for use as a real battery protection system.

## Technologies Used
ESP32 | Embedded C++ | Wokwi | MQTT | HTML | CSS | JavaScript
