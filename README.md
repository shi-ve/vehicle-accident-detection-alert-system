# Vehicle Accident Detection & Alert System

## Project Overview
The Vehicle Accident Detection & Alert System is an Arduino-based project developed to detect possible vehicle accidents and automatically send emergency alerts with GPS location details to predefined mobile numbers.

The system uses an accelerometer to monitor vehicle movement, a GPS module to obtain location coordinates, and a GSM module to send SMS notifications.

## Objectives
- Detect sudden acceleration or impact that may indicate an accident.
- Obtain the vehicle's geographical location using GPS.
- Send emergency SMS alerts through a GSM module.
- Reduce the delay in notifying emergency contacts.

## Hardware Components
- Arduino Uno
- Accelerometer (exact model not documented)
- NEO-6M GPS Module
- SIM900L GSM Module

## Software Tools
- Arduino IDE
- Proteus (circuit simulation)

## Working Principle
1. The accelerometer monitors vehicle movement.
2. A sudden impact or abnormal acceleration is treated as a possible accident.
3. The GPS module obtains the vehicle's location coordinates.
4. The GSM module sends an SMS alert containing the location information to predefined contacts.

## Project Status
Academic team project completed during the first year (2024–25).

**Note:** The original Arduino source code and detailed circuit wiring are currently unavailable. The accelerometer model was not recorded in the project documentation.

## Future Scope
- Improve accident detection accuracy.
- Add a mechanism to reduce false alerts.
- Integrate a mobile application for location tracking.
- Explore improved communication and emergency notification methods.
