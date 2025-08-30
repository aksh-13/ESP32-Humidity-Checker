#include <Wire.h>
#include <Adafruit_BME280.h>
#include <Adafruit_Sensor.h>
#include <Servo.h>

// ---------------- Config ----------------
#define USE_MOCK_MODE false   // set true to force mock mode
#define HUMIDITY_THRESHOLD 60 // % humidity threshold for fan control

// ---------------- BME280 ----------------
Adafruit_BME280 bme;  // I2C
bool bmeFound = false;

// ---------------- Servo ----------------
Servo myServo;
int servoPin = 18; // GPIO18 for servo signal

// ---------------- Mock Variables ----------------
float mockHumidity = 70.0;
bool decreasing = true;

void setup() {
  Serial.begin(115200);
  delay(1000); // Give serial time to open

  if (!USE_MOCK_MODE) {
    // Try to initialize BME280 (default I2C addr 0x76 or 0x77)
    if (bme.begin(0x76)) {
      Serial.println("✅ BME280 found at 0x76");
      bmeFound = true;
    } else if (bme.begin(0x77)) {
      Serial.println("✅ BME280 found at 0x77");
      bmeFound = true;
    } else {
      Serial.println("⚠️ BME280 not detected, switching to MOCK MODE");
      bmeFound = false;
    }
  } else {
    Serial.println("🔧 Running in MOCK MODE (no BME280 needed).");
  }

  // Attach servo
  myServo.attach(servoPin);
  myServo.write(0); // start in OFF position
}

void loop() {
  float humidity;

  // --- Get humidity value ---
  if (USE_MOCK_MODE || !bmeFound) {
    // Fake humidity oscillation between 45% and 75%
    humidity = mockHumidity;
    if (decreasing) {
      mockHumidity -= 2.0;
      if (mockHumidity <= 45.0) decreasing = false;
    } else {
      mockHumidity += 2.0;
      if (mockHumidity >= 75.0) decreasing = true;
    }
    Serial.print("MOCK Humidity: ");
  } else {
    humidity = bme.readHumidity();
    Serial.print("Humidity: ");
  }

  Serial.print(humidity);
  Serial.println(" %");

  // --- Fan control logic ---
  if (humidity < HUMIDITY_THRESHOLD) {
    Serial.println("Humidity normal → Fan OFF");
    myServo.write(0);   // OFF position
  } else {
    Serial.println("Humidity high → Fan ON");
    myServo.write(90);  // ON position
  }

  delay(2000); // 2s delay
}
