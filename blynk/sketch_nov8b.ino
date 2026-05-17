#define BLYNK_TEMPLATE_ID "TMPL6f62sWFsX"
#define BLYNK_TEMPLATE_NAME "ali"
#define BLYNK_AUTH_TOKEN "hSI-VsnBx57yBEyaqI4LEiG1jdR0Em9g"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "doaa";
char pass[] = "douaa282001";
#define BLYNK_AUTH_TOKEN "YourAuthToken"

int ledPin = 14;
int ldrPin = 34;    // LDR connected to ADC pin
int tempPin = 35;   // LM35 connected to ADC pin
int ledState = 0;
int brightness = 0;

BlynkTimer timer;

// PWM setup for ESP32
const int freq = 5000;
const int ledChannel = 0;
const int resolution = 8;

// ----------------- Blynk Widgets -----------------
BLYNK_WRITE(V0) { // LED ON/OFF
  ledState = param.asInt();
  ledcWrite(ledChannel, ledState ? brightness : 0);
}

BLYNK_WRITE(V1) { // Brightness control
  brightness = param.asInt();
  if (ledState == 1)
    ledcWrite(ledChannel, brightness);

  if (brightness > 200)
    Blynk.logEvent("high_brightness", "Brightness is above 200!");
}

// ----------------- Read LDR & Temperature -----------------
void readSensors() {
  // --- LDR ---
  int ldrValue = analogRead(ldrPin);
  int lightPercent = map(ldrValue, 0, 4095, 0, 100);
  Blynk.virtualWrite(V2, lightPercent);
  Serial.print("LDR: "); Serial.print(lightPercent);

  // Auto LED if dark
  if (lightPercent < 30) {
    Blynk.logEvent("dark_room", "Room is too dark! Turning light ON.");
    ledState = 1;
    brightness = 200;
    ledcWrite(ledChannel, brightness);
  }

  // --- LM35 Temperature ---
  int tempValue = analogRead(tempPin);
  float voltage = tempValue * (3.3 / 4095.0);
  float temperatureC = voltage * 100.0; // 10 mV per °C
  Blynk.virtualWrite(V3, temperatureC);
  Serial.print(" | Temp: "); Serial.print(temperatureC); Serial.println(" °C");
}

void setup() {
  Serial.begin(115200);

  // LED PWM setup
  ledcSetup(ledChannel, freq, resolution);
  ledcAttachPin(ledPin, ledChannel);

  pinMode(ldrPin, INPUT);
  pinMode(tempPin, INPUT);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Call readSensors every 2 seconds
  timer.setInterval(2000L, readSensors);
}

void loop() {
  Blynk.run();
  timer.run();
}

