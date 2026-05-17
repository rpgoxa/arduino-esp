#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// --- LCD ---
LiquidCrystal_I2C lcd(0x27, 16, 2);  // Adjust 0x27 if your LCD uses another I2C address

// --- DHT ---
#define DHTPIN 4      // DATA pin connected to Arduino (for blue module, usually left pin)
#define DHTTYPE DHT11  // Change to DHT22 if using DHT22
DHT dht(DHTPIN, DHTTYPE);

unsigned long lastRead = 0;
const long INTERVAL = 3000; // 3 seconds

void setup() {
  lcd.init();
  lcd.backlight();
  dht.begin();

  lcd.setCursor(0, 0);
  lcd.print("DHT Test Starting");
}

void loop() {
  if (millis() - lastRead > INTERVAL) {
    lastRead = millis();

    float temp = dht.readTemperature();
    float hum = dht.readHumidity();

    lcd.clear();

    if (!isnan(temp) && !isnan(hum)) {
      lcd.setCursor(0, 0);
      lcd.print("Temp: ");
      lcd.print(temp);
      lcd.print("C");

      lcd.setCursor(0, 1);
      lcd.print("Hum: ");
      lcd.print(hum);
      lcd.print("%");
    } else {
      lcd.setCursor(0, 0);
      lcd.print("DHT Read Error");
    }
  }
}
