
#include <Servo.h>
int an2 = A1;
int an = A0;
int led2 = 9;
int led3 = 11;
int value ;
int value2 ;
int M1;
int M2;
int M3;
int M4;
void setup() {                      //this code sin't done!
  Serial.begin(9600);
  pinMode(led2,INPUT);          
  pinMode(led3,INPUT);
  myservo.attach(10);

  

}

void loop() {


  value2 = analogRead(an2);
  value = analogRead(an);
  M1 = map(value, 515, 1023, 0, 255 );
  M2 = map(value, 0, 505, 255, 0);
  M3 = map(value2, 515, 1023, 0, 180);
  M4 = map(value2, 0, 514, 180, 0);
  

  if (value >= 505 && value <= 515){
    digitalWrite(led2, LOW);
    digitalWrite(led3, LOW);

  }

  if (value > 515  && value < 1023){
    analogWrite(led2, M1);


  }

  if (value < 505 && value >= 0){
    analogWrite(led3, M2);


  }


}

         