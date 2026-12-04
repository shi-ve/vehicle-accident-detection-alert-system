
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>
#include <TinyGPSPlus.h>
#include <SoftwareSerial.h>

// ---------------- PIN CONFIGURATION ----------------

// GPS: Arduino RX = 4, TX = 3
SoftwareSerial gpsSerial(4, 3);

// GSM: Arduino RX = 7, TX = 8
SoftwareSerial gsmSerial(7, 8);

// ---------------- MODULE OBJECTS ----------------

Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);
TinyGPSPlus gps;

// ---------------- PROJECT SETTINGS ----------------

// Replace with the emergency contact number.
// Include country code, for example: +91XXXXXXXXXX
const char EMERGENCY_NUMBER[] = "+91XXXXXXXXXX";

// Acceleration magnitude threshold in m/s^2
const float IMPACT_THRESHOLD = 25.0;

// Rearming threshold
const float REARM_THRESHOLD = 15.0;

// Minimum time between alerts
const unsigned long ALERT_COOLDOWN = 60000;

// ---------------- VARIABLES ----------------

bool impactArmed = true;
unsigned long lastAlertTime = 0;

// ---------------- GPS FUNCTION ----------------

void updateGPS() {
  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }
}

void collectGPS(unsigned long duration) {
  unsigned long startTime = millis();

  while (millis() - startTime < duration) {
    updateGPS();
  }
}

// ---------------- GSM FUNCTION ----------------

bool waitForGSMPrompt(unsigned long timeout) {
  unsigned long startTime = millis();

  while (millis() - startTime < timeout) {
    if (gsmSerial.available()) {
      char c = gsmSerial.read();

      if (c == '>') {
        return true;
      }
    }
  }

  return false;
}

bool sendSMS(String message) {
  gsmSerial.listen();

  gsmSerial.println("AT");
  delay(500);

  gsmSerial.println("AT+CMGF=1");
  delay(500);

  gsmSerial.print("AT+CMGS=\"");
  gsmSerial.print(EMERGENCY_NUMBER);
  gsmSerial.println("\"");

  if (!waitForGSMPrompt(5000)) {
    gpsSerial.listen();
    return false;
  }

  gsmSerial.print(message);
  gsmSerial.write(26);  // Ctrl+Z to send SMS

  delay(5000);

  gpsSerial.listen();

  return true;
}

// ---------------- ACCIDENT ALERT ----------------

void sendAccidentAlert() {
  Serial.println("Possible accident detected!");

  // Allow time for GPS to update
  gpsSerial.listen();
  collectGPS(5000);

  String message = "EMERGENCY ALERT!\n";
  message += "Possible vehicle accident detected.\n";

  if (gps.location.isValid() &&
      gps.location.age() < 10000) {

    double latitude = gps.location.lat();
    double longitude = gps.location.lng();

    message += "Latitude: ";
    message += String(latitude, 6);

    message += "\nLongitude: ";
    message += String(longitude, 6);

    message += "\nLocation: https://maps.google.com/?q=";
    message += String(latitude, 6);
    message += ",";
    message += String(longitude, 6);

  } else {
    message += "GPS location currently unavailable.";
  }

  Serial.println("Sending emergency SMS...");

  if (sendSMS(message)) {
    Serial.println("SMS submission command completed.");
  } else {
    Serial.println("GSM did not provide the SMS prompt.");
  }
}

// ---------------- SETUP ----------------

void setup() {
  Serial.begin(9600);

  gpsSerial.begin(9600);
  gsmSerial.begin(9600);

  Wire.begin();

  Serial.println("Vehicle Accident Detection System");
  Serial.println("Initializing modules...");

  // Initialize ADXL345
  if (!accel.begin(0x53)) {
    Serial.println("ADXL345 not detected!");
    while (1);
  }

  accel.setRange(ADXL345_RANGE_16_G);
  accel.setDataRate(ADXL345_DATARATE_100_HZ);

  Serial.println("ADXL345 initialized.");

  gpsSerial.listen();

  // Allow an alert immediately after startup
  lastAlertTime = millis() - ALERT_COOLDOWN;

  Serial.println("System ready.");
}

// ---------------- MAIN LOOP ----------------

void loop() {

  // Continuously process GPS data
  updateGPS();

  // Read acceleration
  sensors_event_t event;
  accel.getEvent(&event);

  float x = event.acceleration.x;
  float y = event.acceleration.y;
  float z = event.acceleration.z;

  // Calculate acceleration magnitude
  float magnitude = sqrt(
    (x * x) + (y * y) + (z * z)
  );

  Serial.print("Acceleration magnitude: ");
  Serial.println(magnitude);

  // Rearm after acceleration returns below threshold
  if (magnitude < REARM_THRESHOLD) {
    impactArmed = true;
  }

  // Check for possible accident
  if (magnitude > IMPACT_THRESHOLD &&
      impactArmed &&
      millis() - lastAlertTime >= ALERT_COOLDOWN) {

    impactArmed = false;
    lastAlertTime = millis();

    sendAccidentAlert();
  }

  delay(100);
}
