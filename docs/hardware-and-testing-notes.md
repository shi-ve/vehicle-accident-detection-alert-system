
# Hardware Configuration and Testing Notes

## Assumed Hardware Configuration

| Component | Model |
|---|---|
| Microcontroller | Arduino Uno (ATmega328P) |
| Accelerometer | ADXL345 |
| GPS Module | NEO-6M |
| GSM Module | SIM900L |

## Software
- Arduino IDE
- Embedded C/C++ (Arduino framework)
- Adafruit ADXL345 library
- Adafruit Unified Sensor library
- TinyGPSPlus library

## Implementation Status

The Arduino reference implementation is included in the `src` directory.

The implementation uses acceleration magnitude to identify possible impact events, GPS data to obtain location coordinates, and GSM AT commands to attempt emergency SMS transmission.

## Testing Status

- Source code prepared.
- Hardware configuration assumed for documentation.
- Physical hardware testing not performed.
- Sensor threshold calibration not performed.
- GPS and GSM communication not physically verified.

## Limitations

- ADXL345 is an assumed accelerometer model.
- Accident detection is threshold-based and may produce false alerts.
- GPS availability depends on satellite reception.
- SMS delivery depends on GSM network coverage and module configuration.
- Power supply and circuit connections must be verified before hardware deployment.

## Future Improvements

- Calibrate impact detection thresholds.
- Implement false-positive reduction.
- Add emergency alert cancellation.
- Perform physical hardware testing.
- Improve reliability of GPS and GSM communication.
