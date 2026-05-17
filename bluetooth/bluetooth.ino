#include <SoftwareSerial.h>

SoftwareSerial bt(10, 11); // RX, TX

const int ledPin = 9;

void setup() {
  pinMode(ledPin, OUTPUT);
  bt.begin(9600); // HC-06 default
}

void loop() {
  if (bt.available()) {
    char c = bt.read();

    if (c == '1') {
      digitalWrite(ledPin, HIGH);
    }

    if (c == '0') {
      digitalWrite(ledPin, LOW);
    }
  }
}
