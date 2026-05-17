#include "BluetoothSerial.h"
BluetoothSerial SerialBT;

const int ledPin = 14;
const int ldrPin = 34;

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32_SmartLight"); 
  pinMode(ledPin, OUTPUT);
  pinMode(ldrPin, INPUT);
  Serial.println("Bluetooth Ready. Send 'ON', 'OFF', or 'READ'.");
}

void loop() {
  if (SerialBT.available()) {
    String cmd = SerialBT.readStringUntil('\n');
    cmd.trim(); 
    Serial.println("Received: " + cmd);

    if (cmd.equalsIgnoreCase("ON")) {
      digitalWrite(ledPin, HIGH);-
      SerialBT.println("LED turned ON");
    } 
    else if (cmd.equalsIgnoreCase("OFF")) {
      digitalWrite(ledPin, LOW);
      SerialBT.println("LED turned OFF");
      int lightValue = analogRead(ldrPin);
      Serial.println("LDR Value: " + String(lightValue));
      SerialBT.println("LDR Value: " + String(lightValue));
    } 
    else {
      SerialBT.println("Unaknown command. Use: ON, OFF, or READ");
    }
  }

  delay(200);
}

