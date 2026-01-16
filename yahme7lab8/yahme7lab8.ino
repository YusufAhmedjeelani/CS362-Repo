/*
Yusuf Ahmedjeelani 651422527 yahme7
CS 362 Prof McCarty
 Lab 8 - Interrupt
Lab section 10AM, Taft 204 TA Rohan

Description: Use 2 buttons and interrupt to change states 

References:
https://www.arduino.cc/reference/tr/language/functions/external-interrupts/attachinterrupt/
https://docs.arduino.cc/language-reference/en/functions/time/millis/
https://docs.arduino.cc/built-in-examples/digital/Button/
https://docs.arduino.cc/learn/electronics/lcd-displays/

*/


#include <LiquidCrystal.h>

//LCD PINS
const int rs = 12, en = 11, d4 = 7, d5 = 6, d6 = 5, d7 = 4;
LiquidCrystal display(rs, en, d4, d5, d6, d7);

volatile int currentState = 0;        //Need for digitalInterept to work
unsigned long startMillis = 0;      //Milis counter    
unsigned long time = 0;           //Counts the time past in seconds
const char scrollText[] = " Press button 2 to continue."; 
int scrollIndex = 0;              //The index postion of the LCD on the second row
unsigned long lastScrollTime = 0;        
const unsigned long scrollInterval = 250; 
unsigned long lastDebounceTime = 0;       
const unsigned long debounceDelay = 100;  

void setup() {

  display.begin(16, 2);
  display.print("System on for: ");

  //CHECKS THE BUTTONS FOR AN INTERRUPT SIGNAL
  attachInterrupt(digitalPinToInterrupt(2), interrupt, RISING); 
  attachInterrupt(digitalPinToInterrupt(3), resetText, RISING);

  startMillis = millis();
}

void loop() {
  unsigned long currentMillis = millis();
  
  if (currentMillis - lastDebounceTime >= debounceDelay) { 
    if (currentState == 0) {
      time = (currentMillis - startMillis) / 1000; //Change the time from milis to seconds
      display.setCursor(0, 1);
      display.print(time);
      display.print(" seconds ");
    } 
    else if (currentState == 1) {
      textScroll();
    }//Display interept 
    lastDebounceTime = currentMillis;
  }//Buttons are now able to be used
}

void interrupt() { 
  if (currentState == 0) {
    currentState = 1; //change the state
    display.clear();
    display.print("Interrupted...");
  }
}

void resetText() { 
  if (currentState == 1) {
    currentState = 0; //change state
    startMillis = millis();  //restart the timer
    display.clear();
    display.print("System on for: "); 
  }
}

void textScroll() {
  unsigned long currentMillis = millis();
  if (currentMillis - lastScrollTime >= scrollInterval) {
    lastScrollTime = currentMillis;
    display.setCursor(0, 1);
    
    for (int i = 0; i < 16; i++) {
      display.print(scrollText[(scrollIndex + i) % strlen(scrollText)]);
    }//Loop through lcd lower row
    
    scrollIndex++; //Move the chars along each index of the bottom of LCD
    if (scrollIndex >= strlen(scrollText)) {
      scrollIndex = 0;
    }//Reset back to the start of the row
  }
}
