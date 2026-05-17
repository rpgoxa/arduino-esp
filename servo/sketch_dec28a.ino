#include <Servo.h>
Servo myservo;
int btn = 13;
int led = 8;
int flame = 7;
void setup() {
  pinMode(btn,INPUT);
  pinMode(led,OUTPUT);
  pinMode(flame,INPUT);
  myservo.attach(9);
  Serial.begin(9600);
 

}

void loop() {
  if(digitalRead(btn)== HIGH){
    
    digitalWrite(led,HIGH);
    
    }
     digitalWrite(led,LOW);

   if(digitalRead(flame)==HIGH){

    digitalWrite(led,HIGH);
    
    
    
    }
    digitalWrite(led,LOW);
myservo.write(0);
    if(digitalRead(flame)==HIGH and digitalRead(btn)==HIGH){
      
       myservo.write(180);
       delay(1000);
       myservo.write(0);
      }
    
   Serial.println(digitalRead(btn));
   
   Serial.print(digitalRead(flame));


}

