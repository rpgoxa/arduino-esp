int latchPin = 4;   // ST_CP
int clockPin = 3;   // SH_CP
int dataPin  = 2;   // DS

void setup() {
  pinMode(latchPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(dataPin, OUTPUT);
}

void loop() {
  // Snake length = 3 LEDs
  for (int i = 0; i < 8; i++) {
    byte pattern = 0;

    // Turn on 3 LEDs in a row
    for (int j = 0; j < 3; j++) {
      int pos = i - j;
      if (pos >= 0) pattern |= (1 << pos);
    }

    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, pattern);
    digitalWrite(latchPin, HIGH);

    delay(150);
  }

  // Move back
  for (int i = 6; i >= 0; i--) {
    byte pattern = 0;

    for (int j = 0; j < 3; j++) {
      int pos = i - j;
      if (pos >= 0) pattern |= (1 << pos);
    }

    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, pattern);
    digitalWrite(latchPin, HIGH);

    delay(150);
  }
}

