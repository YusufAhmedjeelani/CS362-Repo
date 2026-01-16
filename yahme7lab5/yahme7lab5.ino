/*
Yusuf Ahmedjeelani 651422527 yahme7
CS 362 Prof McCarty Lab 5 - Multiple Inputs and Outputs
Lab section 10AM, Taft 204 TA Rohan

Description: Use Ardiuno and photolight sensor, Pentometer as individual inputs to turn on lights according to brightness level and play a buzzer tone at a consistant beat based on the pentometer value

Assumptions: The Pentomter will need to rewired from the screen to the arduino so it can read the values. Then wire the buzzer and send out values to the buzzer port accordingly. Wire up the 4 lights and send out on/off
based on birghtness level

References:
https://docs.arduino.cc/language-reference/en/functions/advanced-io/tone/
https://projecthub.arduino.cc/Pavel_N/control-ky-006-buzzer-with-potentiometer-fe480c
https://docs.arduino.cc/built-in-examples/digital/toneMelody/
https://forum.arduino.cc/t/writing-to-console/74307/3
https://www.circuitbasics.com/how-to-use-photoresistors-to-detect-light-on-an-arduino/
https://www.instructables.com/id/How-to-use-a-photoresistor-or-photocell-Arduino-Tu
http://learn.adafruit.com/photocells*/

//PINS
int photoPin = A0; 
int pentoPin = A1;
unsigned long buzzerPrevTime = 0; 
int buzzerPin = 6; 

int toneValues[] = {330, 350, 370, 400, 420, 450}; //Different tones to play
void setup(){
  Serial.begin(9600);
  //INPUT PINS
  pinMode(photoPin, INPUT);
  pinMode(pentoPin, INPUT);

  //OUTPUT PINS
  pinMode(10, OUTPUT); 
  pinMode(9, OUTPUT); 
  pinMode(8, OUTPUT); 
  pinMode(7, OUTPUT); 
  pinMode(buzzerPin, OUTPUT); 
}

void loop() {
  unsigned long currentTime = millis(); 

  int lightValue = analogRead(photoPin); //Read in the photovoltiac sensor value

  if (lightValue < 40) {
    digitalWrite(10, HIGH);
    digitalWrite(9, HIGH);
    digitalWrite(8, HIGH);
    digitalWrite(7, HIGH);
  }//Dark Value

  else if (lightValue < 80) {
    digitalWrite(10, LOW);
    digitalWrite(9, HIGH);
    digitalWrite(8, HIGH);
    digitalWrite(7, HIGH);
  } //Semi Dark Val

  else if (lightValue < 120) {
    digitalWrite(10, LOW);
    digitalWrite(9, LOW);
    digitalWrite(8, HIGH);
    digitalWrite(7, HIGH);
  } // Partially Bright val
  else if (lightValue < 160) {
    digitalWrite(10, LOW);
    digitalWrite(9, LOW);
    digitalWrite(8, LOW);
    digitalWrite(7, HIGH);
  } //Bright val
  
  else {
    digitalWrite(10, LOW);
    digitalWrite(9, LOW);
    digitalWrite(8, LOW);
    digitalWrite(7, LOW);
  } //FUlly Bright val

  int pentoValue = analogRead(pentoPin); //Read in the pentometer value
  int toneVal = 0;
  unsigned long buzzerInterval = 0;

  if (pentoValue < 146) {
     Serial.println(0);
    noTone(buzzerPin); 
  }//TURN OFF BUZZER

  else if (pentoValue < 293) {
    Serial.println(1);
    buzzerInterval = 8000; 
    toneVal = 0;
  }//Interval for 8 secs

  else if (pentoValue < 439) {
        Serial.println(2);
    buzzerInterval = 4000;
    toneVal = 1;
  }//4 seconds interval

  else if (pentoValue < 586) {
        Serial.println(3);
    buzzerInterval = 2000;
    toneVal = 2;     
  }//Interval for 2 secs

  else if (pentoValue < 732) {
      Serial.println(4);
    buzzerInterval = 1000;
    toneVal = 3;
  }//Interval for 1 secs

  else if (pentoValue < 878) {
    Serial.println(5);
    buzzerInterval = 500;  
    toneVal = 4;
  }//Interval for 1/2 secs

  else{
    Serial.println(6);
    buzzerInterval = 0; 
    toneVal = 5;
  }// HIGHEST INTERVAL FOR PENTOMETER FULL BUZZER SOUND


  if (buzzerInterval > 0) {
    if (currentTime - buzzerPrevTime >= buzzerInterval) {
      buzzerPrevTime = currentTime;
      if(buzzerInterval == 500){
        tone(buzzerPin, toneValues[toneVal], 10);
      }
      else{
     tone(buzzerPin, toneValues[toneVal], 1000); //Play the tone that is associated with the interval from the array
      }
    }//Play UNTIL interval

  }//Use buzzer with intervals

  else if (buzzerInterval == 0 && pentoValue >= 878) {
   tone(buzzerPin, toneValues[toneVal]); 
  } //buzzer with NO interval and the pentometer is set all the way to the highest value
  
  else {
    noTone(buzzerPin); 
  }//NO BUZZER

}
