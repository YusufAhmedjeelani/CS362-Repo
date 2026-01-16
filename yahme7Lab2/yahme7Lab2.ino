//Yusuf Ahmedjeelani 651422527 yahme7
//CS 362 Prof McCarty Lab 2 - Three Bit Counter
//Lab section 10AM, Taft 204 TA Rohan

// Description: Use ardiuno to create 3 bit binary calculator

// Assumptions: Need to add extra circuit for 2 buttons and need to wire pins in a easy that represents the three bit calculator

/*SOURCES
https://docs.arduino.cc/built-in-examples/digital/Button/
https://docs.arduino.cc/built-in-examples/digital/Debounce/
https://forum.arduino.cc/t/3-bit-binary-counter-using-leds/525280
https://www.tinkercad.com/things/cl9IAo0Xoo1-3-bit-binary-counter
https://forum.arduino.cc/t/understanding-this-debounce-logic/947806
*/

int i = 0; //COUNTER
int buttonState = 0;     // CURRENT button state
int buttonState2 = 0;    // CURRENT button state
int lastButtonState = LOW;  
int lastButtonState2 = LOW; 

unsigned long lastDebounceTime = 0;  // Timer for when button changed
unsigned long lastDebounceTime2 = 0; /// Timer for when button2 changed
unsigned long delayTIME = 10;    // debounce delay set time

//HELPER FUNCTION TO UPDATE LIGHTS
void sendLight(int ledNUM, bool status) {
  if (status) {
    digitalWrite(ledNUM, HIGH);
  } 
  else {
    digitalWrite(ledNUM, LOW);
  }
}

void setup() {
  pinMode(2, INPUT);//Top Button
  pinMode(3, INPUT);//Bottom Button

  pinMode(12, OUTPUT);//Red light
  pinMode(11, OUTPUT);//Yellow light
  pinMode(10, OUTPUT);//Green light
}

void loop() {

  //DEBOUNCE TOP BUTTON;
  int reading = digitalRead(2);
  if (reading != lastButtonState) {
    lastDebounceTime = millis();  
  }//CHECKS IF THERE WAS AN INPUT AHEAD OF THE TIME

  if ((millis() - lastDebounceTime) > delay) {
    if (reading != buttonState) {
      buttonState = reading;
      if (buttonState == HIGH && i < 7) {
        i++;  
      }//Stay within 0-7
    }//Changes state
  }//CAN NOW CHANGE THE BUTTON STATE

  lastButtonState = reading; //Update the previous state

  //DEBOUNCE BOTTOM BUTTON;

  int reading2 = digitalRead(3);
  if (reading2 != lastButtonState2) {
    lastDebounceTime2 = millis();  
  }//CHECKS IF THERE WAS AN INPUT AHEAD OF THE TIME
  if ((millis() - lastDebounceTime2) > delay) {
    if (reading2 != buttonState2) {
      buttonState2 = reading2;
      if (buttonState2 == HIGH && i > 0) {
        i--;  
      }//Stay within 0-7
    }//Changes state
  }

  lastButtonState2 = reading2; //Update the previous state

  //UPDATES LED via SendLight function
  sendLight(12, ((i >> 2) % 2) == 1); //REPRESENTS 4 (RED LIGHT)
  sendLight(11, ((i >> 1) % 2) == 1); //REPRESENTS 2 (YELLOW LIGHT))
  sendLight(10, ((i >> 0) % 2) == 1); //REPRESENTS 1 (GREEN LIGHT))
}
