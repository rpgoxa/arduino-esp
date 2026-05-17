#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---- PINS ----
const int ledPin = 9;        // LED pin
const int buttonPin = 2;     // Button pin
const int buzzerPin = 8;     // Buzzer pin

// ---- LCD ----
LiquidCrystal_I2C lcd(0x27, 16, 2); // Change 0x27 if your LCD address is different

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP); // button normally HIGH
  pinMode(buzzerPin, OUTPUT);

  lcd.init();      // initialize LCD
  lcd.backlight(); // turn on backlight

  lcd.setCursor(0,0);
  lcd.print("Reaction Timer!");
  lcd.setCursor(0,1);
  lcd.print("Get ready...");
  delay(2000);     // show welcome message
}

void loop() {
  // ---- Get ready message ----
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Get ready...");
  
  // Random delay before LED lights up
  int waitTime = random(2000, 5000); // 2-5 seconds
  delay(waitTime);

  // ---- LED ON + Buzzer ----
  digitalWrite(ledPin, HIGH);
  tone(buzzerPin, 1000, 200); // beep for 200ms

  unsigned long startTime = millis(); // start reaction timer

  // ---- Wait for button press ----
  while (digitalRead(buttonPin) == LOW) {} // button not pressed

  unsigned long reactionTime = millis() - startTime; // calculate reaction time
  digitalWrite(ledPin, LOW); // turn LED off

  // ---- Show reaction time on LCD ----
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Your time:");
  lcd.setCursor(0,1);
  lcd.print(reactionTime);
  lcd.print(" ms");

  delay(2000); // short pause before next round
}
