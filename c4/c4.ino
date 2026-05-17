/* Final merged sketch
   - Arm with "123" -> bomb beeps for `beepDurationMs` (accelerating)
   - If during beeping you enter "231" -> immediate defuse, plays defuse melody
   - Supports passive buzzer (tone()) and active buzzer (digital HIGH)
   - Non-blocking keypad scanning while beeping
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

// ====== CONFIG ======
LiquidCrystal_I2C lcd(0x27, 16, 2); // change address if your module is 0x3F

const unsigned long beepDurationMs = 20000UL; // total beeping time (20s). Change to 10000UL for 10s
const unsigned long intervalStart = 600UL; // initial interval between beeps (ms)
const unsigned long intervalMin   = 100UL; // fastest interval near end (ms)
const unsigned long shortBeepLen  = 70UL;  // how long each short beep is (ms)
const unsigned long finalBeepLen  = 1500UL; // final long alarm (ms) if not defused

const bool activeBuzzer = false; // true = active buzzer (on with digital HIGH), false = passive (use tone/noTone)

// ====== HARDWARE PINS ======
const int buzzerPin = 10;

// Keypad pins & map (4x4)
const byte ROWS = 4;
const byte COLS = 4;
char keysMap[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {9, 8, 7, 6}; // R1..R4
byte colPins[COLS] = {5, 4, 3, 2}; // C1..C4
Keypad keypad = Keypad(makeKeymap(keysMap), rowPins, colPins, ROWS, COLS);

// ====== CODES & STATE ======
const String armCode = "123";
const String defuseCode = "000";

String inputBuffer = "";
bool armed = false;
bool defused = false;
bool exploded = false;

// timing state for beeping
unsigned long armedStartMs = 0;
unsigned long lastBeepCycleMs = 0;
bool buzzerOn = false;
unsigned long buzzerOnStartMs = 0;

void setup() {
  pinMode(buzzerPin, OUTPUT);
  if (activeBuzzer) digitalWrite(buzzerPin, LOW);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("CS2 C4 (mini)");
  lcd.setCursor(0,1);
  lcd.print("Enter Code:");
  delay(800);
  lcd.clear();
  lcd.print("Enter Code:");
}

void loop() {
  // 1) read keypad (non-blocking)
  char k = keypad.getKey();
  if (k) handleKey(k);
231;
  // 2) if armed and not defused, manage beeping timeline
  if (armed && !defused) {
    unsigned long now = millis();
    unsigned long elapsed = now - armedStartMs;

    // if beep duration expired -> final alarm (explosion)
    if (elapsed >= beepDurationMs) {
      doFinalAlarm();
      return;
    }

    // compute remaining fraction -> map to interval between beeps
    unsigned long remaining = beepDurationMs - elapsed;
    unsigned long interval = computeInterval(remaining);

    // beep state machine: start short beep if enough time passed
    if (!buzzerOn) {
      if (now - lastBeepCycleMs >= interval) {
        startShortBeep();
        buzzerOnStartMs = now;
        buzzerOn = true;
      }
    } else {
      // turn off beep after shortBeepLen
      if (now - buzzerOnStartMs >= shortBeepLen) {
        stopBeep();
        lastBeepCycleMs = now;
        buzzerOn = false;
      }
    }

    // update LCD (remaining seconds)
    unsigned long remSec = (remaining + 500) / 1000;
    lcd.setCursor(0,0);
    lcd.print("ARMED ");
    char line[17];
    snprintf(line, sizeof(line), "Left %3lus      ", remSec);
    lcd.setCursor(7,0);
    lcd.print(line); // shows "Left  19s"
    // show obscured input on second row
    lcd.setCursor(0,1);
    lcd.print("Code: ");
    for (unsigned int i=0;i<inputBuffer.length();++i) lcd.print('*');
    for (int s = 0; s < 6 - (int)inputBuffer.length(); ++s) lcd.print(' ');
  }
}

// ======= helper functions =======

void handleKey(char k) {
  if (k == '*') {
    // clear buffer
    inputBuffer = "";
    lcd.setCursor(0,1);
    lcd.print("Cleared         ");
    delay(200);
    if (!armed) {
      lcd.setCursor(0,1);
      lcd.print("Enter Code:     ");
    } else {
      lcd.setCursor(0,1);
      lcd.print("Code: ");
      for (unsigned int i=0;i<inputBuffer.length();++i) lcd.print('*');
    }
    return;
  }
  // accept digits only (ignore A-D)
  if (k >= '0' && k <= '9') {
    inputBuffer += k;
    // limit buffer size
    if (inputBuffer.length() > 8) inputBuffer = inputBuffer.substring(inputBuffer.length()-8);
  }

  // show immediate feedback
  if (!armed) {
    lcd.setCursor(0,1);
    lcd.print("Code: ");
    lcd.print(inputBuffer);
    for (int s=0; s < 8 - (int)inputBuffer.length(); ++s) lcd.print(' ');
  } else {
    lcd.setCursor(0,1);
    lcd.print("Code: ");
    for (unsigned int i=0;i<inputBuffer.length();++i) lcd.print('*');
    for (int s = 0; s < 6 - (int)inputBuffer.length(); ++s) lcd.print(' ');
  }

  // auto-check last N chars for arm / defuse codes
  if (!armed && inputBuffer.length() >= armCode.length()) {
    String tail = inputBuffer.substring(inputBuffer.length() - armCode.length());
    if (tail == armCode) {
      // arm
      inputBuffer = "";
      startArming();
      return;
    }
  }
  if (armed && !defused && inputBuffer.length() >= defuseCode.length()) {
    String tail = inputBuffer.substring(inputBuffer.length() - defuseCode.length());
    if (tail == defuseCode) {
      // defuse immediately
      doDefuse();
      inputBuffer = "";
      return;
    }
  }
}

void startArming() {
  armed = true;
  defused = false;
  exploded = false;
  armedStartMs = millis();
  lastBeepCycleMs = millis();
  buzzerOn = false;
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("ARMED ");
  lcd.setCursor(0,1);
  lcd.print("Beeping...");
}

// Defuse: stop beeps and play defuse melody
void doDefuse() {
  armed = false;
  defused = true;
  stopBeep();
  noTone(buzzerPin); // safe to call regardless
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("DEFUSED!");
  lcd.setCursor(0,1);
  lcd.print("Nice job!");
  playDefuseMelody();
  delay(600); // short pause after melody
  lcd.clear();
  lcd.print("Enter Code:");
}

// Final alarm / "explosion"
void doFinalAlarm() {
  // stop any short beep
  stopBeep();
  noTone(buzzerPin);
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("FINAL ALARM!");
  // final long sound (blocking so it's noticeable)
  if (activeBuzzer) {
    digitalWrite(buzzerPin, HIGH);
    delay(finalBeepLen);
    digitalWrite(buzzerPin, LOW);
  } else {
    tone(buzzerPin, 1200);
    delay(finalBeepLen);
    noTone(buzzerPin);
  }
  // show BOOM then reset state
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("BOOM! (done)   ");
  armed = false;
  exploded = true;
  defused = false;
  inputBuffer = "";
  delay(1200);
  lcd.clear();
  lcd.print("Enter Code:     ");
}

// compute linear interval between beeps based on remaining time
unsigned long computeInterval(unsigned long remainingMs) {
  float frac = (float)remainingMs / (float)beepDurationMs; // 1->0
  float interval = (float)intervalMin + ((float)intervalStart - (float)intervalMin) * frac;
  if (interval < (float)intervalMin) interval = intervalMin;
  return (unsigned long)interval;
}

void startShortBeep() {
  if (activeBuzzer) {
    digitalWrite(buzzerPin, HIGH);
  } else {
    tone(buzzerPin, 900);
  }
}

void stopBeep() {
  if (activeBuzzer) {
    digitalWrite(buzzerPin, LOW);
  } else {
    noTone(buzzerPin);
  }
}

// ====== Defuse melody ======
void playDefuseMelody() {
  if (activeBuzzer) {
    // rhythmic blips for active buzzers
    for (int i = 0; i < 4; i++) {
      digitalWrite(buzzerPin, HIGH);
      delay(120);
      digitalWrite(buzzerPin, LOW);
      delay(60);
    }
  } else {
    // Passive buzzer melody (upbeat triumphant)
    const int melody[] = {523, 659, 784, 1046, 880}; // C5, E5, G5, C6, A5
    const int durations[] = {140, 120, 140, 220, 180};
    const int notes = sizeof(melody) / sizeof(melody[0]);
    for (int i = 0; i < notes; i++) {
      tone(buzzerPin, melody[i]);
      delay(durations[i]);
      noTone(buzzerPin);
      delay(40);
    }
  }
}

