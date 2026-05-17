  int latchPin = 4;   // ST_CP
int clockPin = 3;   // SH_CP
int dataPin  = 2;   // DS

void setup() {
  pinMode(latchPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(dataPin, OUTPUT);
}

void loop() {
  // Left to right
  for (int i = 0; i < 8; i++) {
    byte leds = 1 << i;

    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, leds);
    digitalWrite(latchPin, HIGH);

    delay(200);
  }

  // Right to left
  for (int i = 6; i > 0; i--) {
    byte leds = 1 << i;

    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, leds);
    digitalWrite(latchPin, HIGH);

    delay(200);
  }
}
