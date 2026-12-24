# 3S Li-ion Battery Monitoring System (Simulation)

ESP32 firmware that monitors three cell voltages, pack current and temperature, estimates State of Charge (SoC) and opens a relay on a fault.

## Features
- Passive balancing logic (yellow LEDs stand in for bleed resistors)
- Live MQTT dashboard: open `dashboard.html` in a browser (public test broker, so use a unique topic and send no private data)
- SoC: voltage table for the starting value, then coulomb counting
- Protection with hysteresis: over-voltage (>4.20 V), under-voltage (<3.00 V), over-temperature (>55 °C), over-current (>3 A)
- LCD status, LEDs, buzzer and CSV log on the serial monitor

## Run in Wokwi
1. Create a new ESP32 project on wokwi.com.
2. Replace `sketch.ino` and `diagram.json`; add `bms.h` and `libraries.txt`.
3. Press Play. Turn the pots and change the NTC temperature to trigger faults.

## Test the logic on a PC
`g++ test_bms.cpp -o test && ./test`

## Limitations
Simulation only: potentiometers stand in for cells and the current sensor. No cell balancing. Thresholds and the SoC table are illustrative and need validation on real hardware.

## Test results (fill after running)
| Test | Expected | Observed |
|---|---|---|
| Cell above 4.20 V | OV, relay off | |
| Cell below 3.00 V | UV, relay off | |
| Temperature above 55 °C | OT, relay off | |
| Current above 3 A | OC, relay off | |
