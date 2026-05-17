int latchPin = 4;   // ST_CP
int clockPin = 3;   // SH_CP
int dataPin  = 2;   // DS

void setup() {
  pinMode(latchPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(dataPin, OUTPUT);
}

void loop() {
  for (int number = 0; number < 256; number++) {
    digitalWrite(latchPin, LOW);                  // Prepare shift register
    shiftOut(dataPin, clockPin, MSBFIRST, number); // Send number as 8 bits
    digitalWrite(latchPin, HIGH);                 // Show it on LEDs

    delay(200); // Adjust speed of counting
  }
}
