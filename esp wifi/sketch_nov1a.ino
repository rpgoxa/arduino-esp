#include <WiFi.h>
#include <HTTPClient.h>

// Pin setup
const int lm35Pin = 34;     // LM35 analog output
const int ldrPin  = 35;     // LDR analog output
const int trigPin = 26;
const int echoPin = 27;

// Wi-Fi credentials
const char* ssid     = ".";
const char* password = "ali123ali";

// Google Apps Script URL
String scriptURL = "hhttps://script.google.com/macros/s/AKfycbxx0mEL1uom2ECF2Z_WfY7JQ6TBR55OBlCR7DG4GDpYxnM6lpAoMukdEnF5TLEW6KeJ3g/exec";  // Replace with your Web App URL

// Function to read distance (cm)
float readDistanceCM() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000); // microseconds
  if (duration == 0) return -1;  // No echo detected
  return duration / 58.0;        // Convert to cm
}

void setup() {
  Serial.begin(115200);
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
}

void loop() {
  // Read LM35 (10mV per °C)
  int lm35Raw = analogRead(lm35Pin); // 0–4095 (ESP32 ADC)
  float voltage = (lm35Raw / 4095.0) * 3.3; // Convert ADC to voltage
  float temperature = voltage * 100.0;      // 10 mV/°C → multiply by 100

  // Read LDR (0–4095 → brightness)
  int ldrRaw = analogRead(ldrPin);
  int lightPercent = map(ldrRaw, 0, 4095, 0, 1000); // invert: brighter = higher %

  // Read Distance
  float distance = readDistanceCM();

  // Print readings to Serial Monitor
  Serial.print("Temp: "); Serial.print(temperature); Serial.print(" °C  ");
  Serial.print("Dist: "); Serial.print(distance); Serial.print(" cm  ");
  Serial.print("Light: "); Serial.print(lightPercent); Serial.println(" %");

  // Send to Google Sheets
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = scriptURL + "?temp=" + String(temperature, 1) +
                 "&dist=" + String(distance, 1) +
                 "&light=" + String(lightPercent);
    http.begin(url);
    int code = http.GET();
    Serial.println(code == 200 ? "Data sent to Google Sheet!" : "Error sending data");
    http.end();
  }

  delay(20000); // Wait 20 seconds before next reading
}