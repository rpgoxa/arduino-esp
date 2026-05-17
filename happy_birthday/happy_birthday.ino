#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---- PINS ----
#define BUZZER 8
#define LED1   7
#define LED2   6
#define LED3   5
#define LED4   4

// ---- LCD (try 0x3F if screen stays blank) ----
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---- NOTE FREQUENCIES ----
#define G4 392
#define A4 440
#define B4 494
#define C5 523
#define D5 587
#define E5 659
#define F5 698
#define G5 784

// ---- HAPPY BIRTHDAY MELODY ----
int melody[] = {
  G4, G4, A4, G4, C5, B4,
  G4, G4, A4, G4, D5, C5,
  G4, G4, G5, E5, C5, B4, A4,
  F5, F5, E5, C5, D5, C5
};

// 4 = quarter note, 8 = eighth note, 2 = half note
int durations[] = {
  8, 8, 4, 4, 4, 2,
  8, 8, 4, 4, 4, 2,
  8, 8, 4, 4, 4, 4, 4,
  8, 8, 4, 4, 4, 2
};

int leds[] = {LED1, LED2, LED3, LED4};
int ledIndex = 0;

// ---- HELPERS ----
void allOn()  { for (int i = 0; i < 4; i++) digitalWrite(leds[i], HIGH); }
void allOff() { for (int i = 0; i < 4; i++) digitalWrite(leds[i], LOW);  }

void flashAll(int times, int speed) {
  for (int i = 0; i < times; i++) {
    allOn();  delay(speed);
    allOff(); delay(speed);
  }
}

void playNote(int note, int dur) {
  int ms = 1000 / dur;

  // Wave pattern — each note lights next LED
  allOff();
  digitalWrite(leds[ledIndex], HIGH);
  ledIndex = (ledIndex + 1) % 4;

  tone(BUZZER, note, ms);
  delay(ms * 1.3);
  noTone(BUZZER);
}

// ---- SETUP ----
void setup() {
  lcd.init();
  lcd.backlight();

  for (int i = 0; i < 4; i++) pinMode(leds[i], OUTPUT);
  pinMode(BUZZER, OUTPUT);

  // --- PHASE 1: Intro message ---
  lcd.setCursor(0, 0);
  lcd.print(" To my best");
  lcd.setCursor(0, 1);
  lcd.print(" friend 4ever");
  flashAll(3, 300);
  delay(800);

  // --- PHASE 2: Birthday screen ---
  lcd.clear();
  lcd.setCursor(1, 0);
  lcd.print("Happy Birthday");
  lcd.setCursor(5, 1);
  lcd.print("Ali!");
  delay(400);

  // --- PHASE 3: Play melody with LED wave ---
  int total = sizeof(melody) / sizeof(melody[0]);
  for (int i = 0; i < total; i++) {
    playNote(melody[i], durations[i]);
  }

  allOff();
  delay(400);

  // --- PHASE 4: Final message ---
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("HBD my nigga:)");
  lcd.setCursor(0, 1);
  lcd.print("best frnd 4ever");

  // Celebration flash at the end
  flashAll(6, 150);
  allOff();
}

void loop() {
  // plays once, stays on final message
}