# IoT-Based-Smart-Auto-Pet-Feeder
A smart domestic solution featuring weight-based dispensing and remote mobile monitoring via the Blynk IoT platform.

**Link Video**: https://drive.google.com/file/d/1LtQPU6bdyPJ80zYJ_NKYVyDiF7OioTjp/view

## Project Overview
An automated pet care system designed to solve irregular feeding schedules. The device monitors food weight in real-time and allows owners to trigger feeding remotely through a mobile interface.

## Key Features
*   **IoT Integration (Blynk)**: Enables remote control of the servo-driven valve and provides real-time status updates via a smartphone app.
*   **Weight-Based Detection**: Uses an HX711 module and 1kg load cell to monitor food availability with a 13g "Empty" threshold.
*   **Power Management**: Implements `WIFI_LIGHT_SLEEP` mode to conserve energy while maintaining a persistent connection to the Blynk server.
*   **Non-Blocking Scheduling**: Uses `millis()` for sensor readings to ensure the system remains responsive to user commands at all times.

## Hardware Stack
*   ESP8266 (Wi-Fi Microcontroller).
*   HX711 & 1kg Load Cell (Weight Sensor).
*   MG90S Servo (Valve Actuator).
*   Blynk Cloud Platform (Mobile Interface).

## System Logic
1.  **Sensing**: The load cell monitors weight; if weight $\le 13g$, the Red LED triggers.
2.  **Remote Command**: Users press a button in Blynk, waking the system from sleep to rotate the servo 180°.
3.  **Optimization**: The system enters sleep mode after 10 seconds of inactivity to maximize battery life.
