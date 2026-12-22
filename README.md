ESP32 WiFi Smart Light Monitoring

Project Description

This project uses an ESP32 microcontroller and an LDR sensor to monitor light intensity.

The sensor readings are sent to ThingSpeak through WiFi. A buffer stores readings temporarily when WiFi is disconnected.

Components Used

- ESP32
- LDR Sensor Module
- LED
- 220 Ohm Resistor
- Wokwi Simulator
- ThingSpeak IoT Platform

Features

1. Reads light intensity using an LDR sensor.
2. Connects ESP32 to WiFi.
3. Publishes sensor readings to ThingSpeak.
4. Detects WiFi disconnection.
5. Stores readings in a temporary buffer while offline.
6. Attempts WiFi reconnection.
7. Uploads buffered readings after reconnection.

Pin Connections

Component| ESP32 Pin
LDR AO| GPIO 34
LDR VCC| 3V3
LDR GND| GND
LED| GPIO 2

Software Used

- Arduino C++
- Wokwi ESP32 Simulator
- ThingSpeak

How to Run

1. Open the Wokwi project.
2. Upload the ESP32 program.
3. Start the simulation.
4. Monitor sensor readings in Serial Monitor.
5. Open ThingSpeak to view uploaded readings.
6. Observe offline buffering and WiFi reconnection.

Expected Output

- LDR readings displayed in Serial Monitor.
- Readings stored during WiFi disconnection.
- WiFi reconnection attempted.
- Buffered readings uploaded after reconnection.

Project Evidence

Screenshots of the ESP32 simulation, WiFi reconnection and ThingSpeak dashboard are included in this repository.

Conclusion

This project demonstrates an IoT-based smart light monitoring system with WiFi communication, temporary offline data buffering and reconnection handling.
