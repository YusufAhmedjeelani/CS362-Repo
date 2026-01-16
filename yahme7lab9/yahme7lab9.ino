/*
  Yusuf Ahmedjeelani
  CS 362 Prof McCarty
  Lab 9 - RGB LEDS and Joysticks
  Lab section 10AM, Taft 204 TA Rohan

  Description: Use the joystick and pontometer to change a RGB led as well as seperate Red, Green and Blue led lights
 
  References: 
  https://arduinogetstarted.com/tutorials/arduino-rgb-led
  https://arduinogetstarted.com/tutorials/arduino-joystick
  https://support.arduino.cc/hc/en-us/articles/9350537961500-Use-PWM-output-with-Arduino
  https://docs.arduino.cc/built-in-examples/digital/BlinkWithoutDelay/
  https://arduinogetstarted.com/tutorials/arduino-joystick
  https://docs.arduino.cc/built-in-examples/usb/JoystickMouseControl/
  https://www.instructables.com/How-to-use-Potentiometer-Arduino-Tutorial/
  https://docs.arduino.cc/language-reference/en/functions/math/map/

 */

//Analog pins for the joystick
const int xAxis = A0;       
const int yAxis = A1; 


int xValue = 0; // To store value of the X axis
int yValue = 0; // To store value of the Y axis

//FOR THE RGB LED
const int PIN_RED   = 5;
const int PIN_GREEN = 6;
const int PIN_BLUE  = 3;

//Time for milis
long duration = 100;
long prevTime = 0;

void setup() {
  Serial.begin(9600) ;

  pinMode(11, OUTPUT); //BLUE LED
  pinMode(10, OUTPUT);//RED LED
  pinMode(9, OUTPUT);//GREEN LED

  pinMode(A2, INPUT);//PENTOMETER

pinMode(PIN_RED,   OUTPUT);
pinMode(PIN_GREEN, OUTPUT);
pinMode(PIN_BLUE,  OUTPUT);

}

void loop() {
  long currTime = millis();
  if((currTime - prevTime) > duration){
    //READ IN THE ANALOG VALUES
    xValue = analogRead(xAxis);
    yValue = analogRead(yAxis);
    int pentoValue = analogRead(A2);

    //MAP JOYSTICK VALUES FROM 0-1023 to a RGB 0 to 255 value
    xValue = map(xValue, 0, 1023, 0, 255);  // Red
    yValue = map(yValue, 0, 1023, 0, 255);  // Green

    pentoValue = map(pentoValue, 0, 1023, 0, 255); // Blue 

    //Write 0-255 values to the RGB LED
    analogWrite(PIN_RED, xValue);
    analogWrite(PIN_GREEN, yValue);
    analogWrite(PIN_BLUE, pentoValue);

    //Write 0-255 values for full brightness to off for SINGLE LED
    analogWrite(11, pentoValue);  // Blue LED
    analogWrite(10, yValue);      // Red LED
    analogWrite(9, xValue);       // Green LED
    
    prevTime = currTime;
  }
}

