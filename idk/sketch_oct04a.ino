#include <IRremote.h>

int gled = 8;
int yled = 7;
int rled = 6;
const int RECV_PIN = 2;

void setup() {
  Serial.begin(9600);
  pinMode(gled, OUTPUT);
  pinMode(yled, OUTPUT);
  pinMode(rled, OUTPUT);
  IrReceiver.begin(RECV_PIN, ENABLE_LED_FEEDBACK); 
  Serial.println("IR Activating...");
  Serial.println("IR Ready...");
}

void loop() {
  if (IrReceiver.decode()) {
    Serial.println(IrReceiver.decodedIRData.decodedRawData, HEX);
    IrReceiver.resume(); // Print the hex code
    unsigned long code = IrReceiver.decodedIRData.decodedRawData; // store in a variable
  
    // Compare with actual hex numbers (without quotes!)
    if (code == 0xFF00BF00) {
      digitalWrite(rled, HIGH);
    }
    if (rled ==HIGH && code == 0xFF00BF00){
      
      digitalWrite(rled, LOW);
      }
    
    if (code == 0xFE01BF00) {
      digitalWrite(gled, HIGH);
    }
    
    IrReceiver.resume(); // Ready for next
  }
}
