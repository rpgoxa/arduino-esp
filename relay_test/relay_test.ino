// Relay control pin
const int relayPin = 7;

void setup() {
  // Set D7 as OUTPUT
  pinMode(relayPin, OUTPUT);
  
  // Make sure relay starts OFF
  digitalWrite(relayPin, HIGH); // active LOW relay, HIGH = OFF
}

void loop() {
  // Turn relay ON (green LED should light)
  digitalWrite(relayPin, LOW); // active LOW
  delay(1000); // keep it on for 1 second

  // Turn relay OFF (red LED should light)
  digitalWrite(relayPin, HIGH);
  delay(1000); // keep it off for 1 second
}
