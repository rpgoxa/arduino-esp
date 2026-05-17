#include <SoftwareSerial.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// --- Bluetooth ---
SoftwareSerial bt(2, 3); // RX, TX

// --- LCD ---
LiquidCrystal_I2C lcd(0x27, 16, 2);

// --- Pins ---
const int gasLedPin = 8;       // Gas alert LED
const int pirPin = 7;          // PIR sensor
const int pirLedPin = 10;      // PIR LED
const int buzzerPin = 9;       // Buzzer
const int gasPin = A0;         // Gas sensor analog pin
const int DHTPin = 4;          // DHT data pin

// --- Variables ---
String command = "";
bool alertMotion = false;
bool alertGas = false;
const int GAS_THRESHOLD = 300;  // Adjust based on your sensor

// --- DHT Setup ---
#define DHTTYPE DHT11   // Change to DHT22 if you have it
DHT dht(DHTPin, DHTTYPE);
unsigned long lastDHTRead = 0;
const long DHT_INTERVAL = 3000; // 3 seconds

void setup() {
  // Pins
  pinMode(gasLedPin, OUTPUT);
  pinMode(pirLedPin, OUTPUT);
  pinMode(pirPin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(gasLedPin, LOW);
  digitalWrite(pirLedPin, LOW);
  digitalWrite(buzzerPin, LOW);

  // Serial
  Serial.begin(9600);
  bt.begin(9600);

  // LCD
  lcd.init();
  lcd.backlight();

  // DHT
  dht.begin();

  Serial.println("System Ready");
}

void loop() {
  // --- Bluetooth Commands ---
  while (bt.available()) {
    char c = bt.read();
    if (c == '\n') {
      command.trim();

      if (command == "LED ON") {
        digitalWrite(gasLedPin, HIGH);
        bt.println("Gas LED is ON");
      } 
      else if (command == "LED OFF") {
        digitalWrite(gasLedPin, LOW);
        bt.println("Gas LED is OFF");
      } 
      else {
        bt.println("Unknown command");
      }

      command = "";
    } else {
      command += c;
    }
  }

  // --- PIR Motion Detection ---
  int pirState = digitalRead(pirPin);
  if (pirState == HIGH && !alertMotion) {
    alertMotion = true;
    digitalWrite(pirLedPin, HIGH);

    bt.println("ALERT! Motion Detected");
    Serial.println("Motion Detected");
  }

  if (pirState == LOW && alertMotion) {
    alertMotion = false;
    digitalWrite(pirLedPin, LOW);
  }

  // --- Gas Sensor Detection ---
  int gasValue = analogRead(gasPin);
  if (gasValue > GAS_THRESHOLD && !alertGas) {
    alertGas = true;
    digitalWrite(gasLedPin, HIGH);
    digitalWrite(buzzerPin, HIGH);

    bt.println("ALERT! Gas Detected");
    Serial.println("Gas Detected");
  }

  if (gasValue <= GAS_THRESHOLD && alertGas) {
    alertGas = false;
    digitalWrite(gasLedPin, LOW);
    digitalWrite(buzzerPin, LOW);
  }

  // --- DHT Temperature & Humidity (LCD always shows this) ---
  if (millis() - lastDHTRead > DHT_INTERVAL) {
    lastDHTRead = millis();
    float temp = dht.readTemperature();
    float hum = dht.readHumidity();

    if (!isnan(temp) && !isnan(hum)) {
      lcd.setCursor(0, 0);
      lcd.print("Temp: ");
      lcd.print(temp);
      lcd.print("C  ");

      lcd.setCursor(0, 1);
      lcd.print("Hum:  ");
      lcd.print(hum);
      lcd.print("%  ");
    }
  }
}



