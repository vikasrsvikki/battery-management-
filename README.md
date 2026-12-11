# battery-management-
ESP32 based Smart Battery Monitoring System using IoT and Firebase
1. Project Overview

The Smart Battery Monitoring System is an IoT-based project developed using the ESP32 microcontroller to monitor battery voltage and temperature in real time.

The system uses a voltage divider circuit to measure battery voltage and a DHT22 sensor to monitor temperature. Based on the measured values, the ESP32 identifies the battery condition and provides visual and audio alerts using LEDs and a buzzer.

The collected sensor readings are transmitted to Firebase Realtime Database through Wi-Fi, allowing remote monitoring and historical data storage.

2. Objectives

Monitor battery voltage in real time.

Measure battery temperature.

Identify battery operating conditions.

Provide alerts using LEDs and a buzzer.

Upload sensor readings to Firebase.

Store historical battery monitoring data.

Design a PCB using KiCad.

3. Components Used

Component

Purpose

ESP32

Main microcontroller

Potentiometer

Simulates battery voltage in Wokwi

Voltage Divider

Scales battery voltage

DHT22

Temperature and humidity measurement

Green LED

Indicates GOOD condition

Yellow LED

Indicates LOW condition

Red LED

Indicates CRITICAL/OVERHEAT condition

Buzzer

Audio alert

Resistors

Voltage division and current limiting

Firebase

Cloud data storage

4. Working Principle

The voltage divider scales the battery voltage to a safe measurement level.

The ESP32 reads the voltage and temperature values.

The program compares the readings with predefined threshold values.

LEDs and buzzer indicate the battery condition.

ESP32 connects to Wi-Fi and sends readings to Firebase Realtime Database.

Firebase stores the latest readings and historical records.

5. Battery Status Conditions

Condition

Description

GOOD

Battery voltage is within the normal range

LOW

Battery voltage is below the normal range

CRITICAL

Battery voltage reaches the critical threshold

OVERHEAT

Temperature exceeds 45°C

6. Circuit Design

The project circuit consists of:

ESP32 microcontroller.

Battery voltage sensing circuit.

DHT22 temperature sensor.

Three status LEDs.

Buzzer alert circuit.

The circuit is simulated using Wokwi, and the PCB design is developed using KiCad.

7. Software and Tools

Arduino IDE / ESP32 Arduino framework

Wokwi Simulator

Firebase Realtime Database

KiCad PCB Design Software

GitHub for project version control

8. IoT Integration

Firebase Realtime Database is used to store battery monitoring information.

The database maintains:

Battery voltage

Temperature

Battery status

Timestamp

Historical readings

9. Project Testing

The system has been tested under four operating conditions:

GOOD

LOW

10. Future Improvements

Add battery state-of-charge estimation.

Develop a real-time web or mobile dashboard.

Add battery health monitoring.

Implement low-battery notifications.

Improve the PCB design for practical hardware implementation.

11. Conclusion

The Smart Battery Monitoring System demonstrates the integration of embedded systems and IoT technology for battery monitoring. By combining ESP32, voltage sensing, temperature monitoring, LED and buzzer alerts, and Firebase cloud storage, the project provides a foundation for remote battery condition monitoring.

Project: Smart Battery Monitoring System Using ESP32 and IoT

Organization: Megamp Industries Pvt. Ltd.

Candidate Roll Number: 4NI23EC121

Repository: Megamp-Smart-Battery-Monitor

CRITICAL

OVERHEAT

The Wokwi simulation successfully demonstrates the status indication, sensor readings, Wi-Fi connectivity, and Firebase data upload.
