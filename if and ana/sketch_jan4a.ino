
int an = A0;
int led = 10;
int led2 = 9;
int led3 = 11;
int value ;
void setup() {
  Serial.begin(9600);
  pinMode(10,INPUT);
  pinMode(9,INPUT);
  pinMode(11,INPUT);
  

}

void loop() {

  value = analogRead(an);

  if (value == 0){

    digitalWrite(led, LOW);
    digitalWrite(led2,LOW);
    digitalWrite(led3, LOW);

  }

  if (value > 0  && value < 509){

    digitalWrite(led, LOW);
    digitalWrite(led2,LOW);
    digitalWrite(led3, LOW);



  }

  if (value > 509 && value < 800){

    digitalWrite(led, LOW);
    digitalWrite(led2, HIGH);
    digitalWrite(led3, LOW);


  }

  if (value > 800 && value < 1023 ){


    digitalWrite(led, LOW);digitalWrite(led2, LOW);digitalWrite(led3, HIGH);
  }

}
         