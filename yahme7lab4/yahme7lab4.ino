//Yusuf Ahmedjeelani 651422527 yahme7
//CS 362 Prof McCarty Lab 4 - Photolight display
//Lab section 10AM, Taft 204 TA Rohan

//Description: Use Ardiuno and photolight sensor to read light input and output the sensitivity level and time since last reset.

//Assumptions: Will need to rewire light sensor to breadboard and connect the sensor with prexisiting 5V line.


#include <LiquidCrystal.h>
#include <string.h>

/*References: 
https://www.arduino.cc/reference/en/language/functions/time/millis/
https://www.norwegiancreations.com/2017/09/arduino-tutorial-using-millis-instead-of-delay/
https://docs.arduino.cc/built-in-examples/digital/BlinkWithoutDelay/
https://www.arduino.cc/en/Tutorial/LiquidCrystalScroll
https://www.arduino.cc/en/Tutorial/LibraryExamples/HelloWorld
https://www.arduino.cc/reference/en/libraries/liquidcrystal/
https://docs.arduino.cc/learn/electronics/lcd-displays/
https://www.programmingelectronics.com/sprintf-arduino/
https://www.instructables.com/How-to-use-a-photoresistor-or-photocell-Arduino-Tu/
https://www.circuitbasics.com/how-to-use-photoresistors-to-detect-light-on-an-arduino/
*/

int photoPin = A0; 
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
unsigned long prevTime = 0; 
const long interval = 200; 

LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

const char *myCharArray = { "This is myCharArray"};
void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2); 
  pinMode(10, OUTPUT); //Red light on Breadboard
}

void loop() {
  unsigned long currentTime = millis(); 

  if (currentTime - prevTime > interval) {
    prevTime = currentTime;

    int lightValue = analogRead(photoPin); //Input light values
    lcd.clear(); 
    digitalWrite(10, LOW);
    //Decide and print out the light conditions
    lcd.setCursor(0, 0); 
    if (lightValue < 10) {
      lcd.print("dark");
     digitalWrite(10, HIGH);
     //Serial.print(myCharArray);

    } 
    else if (lightValue < 30) {
      lcd.print("partially dark");
    } 
    else if (lightValue < 50) {
      lcd.print("medium");
    } 
    else if (lightValue < 150) {
      lcd.print("fully lit");
    } 
    else {
      lcd.print("brightly lit");
    }
  
    lcd.setCursor(0, 1); 
    lcd.print(currentTime);//Print time
  }//Loop to work with the rest time
}
