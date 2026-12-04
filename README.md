
# Vehicle Accident Detection & Alert System

An Arduino-based academic project designed to detect possible vehicle accidents and send emergency SMS notifications with GPS location information.

## Project Overview

The system uses an accelerometer to monitor vehicle movement. When acceleration exceeds a predefined threshold, the controller treats the event as a possible accident, retrieves GPS coordinates, and attempts to send an emergency SMS through a GSM module.

## System Architecture

```text
ADXL345 Accelerometer
         |
         v
     Arduino Uno
         |
    +----+----+
    |         |
    v         v
NEO-6M GPS  SIM900L GSM
    |         |
    v         v
Location   Emergency SMS
Coordinates  Alert
```

## Hardware Components

| Component | Model |
|---|---|
| Microcontroller | Arduino Uno |
| Accelerometer | ADXL345 (assumed) |
| GPS Module | NEO-6M |
| GSM Module | SIM900L |

## Software and Technologies

- Embedded C/C++ (Arduino IDE)
- Arduino Wire Library
- Adafruit ADXL345 Library
- TinyGPSPlus Library
- GSM AT Commands

## Repository Structure

```text
vehicle-accident-detection-alert-system/
│
├── README.md
├── src/
│   ├── Vehicle_Accident_Detection.ino
│   └── README.md
│
└── docs/
    ├── project-details.md
    ├── hardware-and-testing-notes.md
    ├── Vehicle_Accident_Detection_Project_Report.docx
    └── Vehicle_Accident_Detection_PPT.pptx
```

## Key Features

- Acceleration-based possible impact detection
- GPS-based location retrieval
- GSM-based emergency SMS transmission
- Google Maps location link in alert message
- Cooldown mechanism to limit repeated alerts

## Project Status

**Project:** Academic implementation completed.

**Hardware configuration:** Arduino Uno, ADXL345, NEO-6M GPS and SIM900L GSM.

**Software implementation:** Reconstructed Arduino Embedded C/C++ reference implementation.

**Verification:** Hardware testing records are unavailable. The published implementation has not been independently validated.

## Future Scope

- Improve accident detection accuracy.
- Reduce false-positive alerts.
- Add emergency alert cancellation.
- Integrate a mobile application.
- Validate the system through physical hardware testing.

## Project Documentation

Refer to the `docs/` directory for the original academic report, presentation, technical details, and testing notes.
