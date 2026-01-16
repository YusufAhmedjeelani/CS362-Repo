//Yusuf Ahmedjeelani 651422527 yahme7
//CS 362 Prof McCarty Lab 1 - Blinking lights
//Lab section 10AM, Taft 204 TA Rohan

//Description: Use Ardiuno to create a row of blinking lights

//Assumptions: Will need to modify breadboard circuit to accomidate a 2nd diode and will need to figure how to ground both lights

/*References: 
https://docs.arduino.cc/built-in-examples/digital/BlinkWithoutDelay/
https://docs.arduino.cc/built-in-examples/basics/Blink/
https://www.arduino.cc/reference/en/language/functions/time/millis/
https://www.norwegiancreations.com/2017/09/arduino-tutorial-using-millis-instead-of-delay/
https://docs.arduino.cc/built-in-examples/digital/BlinkWithoutDelay/
*/
unsigned long prevTime = 0; //Last time led was updated
const long interval = 600; //Set time to blink led
int caseT = 0; //checks which case to do
void setup() {
  // put your setup code here, to run once:
  pinMode(10, OUTPUT); //Red light on Breadboard
  pinMode(7, OUTPUT); //Green light on Breadboard
  pinMode(13, OUTPUT); //Built in Arduino Light

}

void loop() {
  // put your main code here, to run repeatedly:

  unsigned long currentTime = millis(); //Start stopwatch


  if(currentTime - prevTime > interval){
    prevTime = currentTime;

      if( caseT == 0){

        digitalWrite(13, HIGH);//Turn on light
        digitalWrite(10, LOW);//Turn on light
        digitalWrite(7, LOW);//Turn on light

        caseT++;// Update case
      }//Light Arduino light and turn OFF Green and Red light

       else if(  caseT == 1){

        digitalWrite(13, LOW);//Turn off light
        digitalWrite(10, HIGH);//Turn on light
        digitalWrite(7, LOW);//Turn on light
        caseT++;
      }//Arduino light and Green light OFF and turn ON RED Light 

      else if (caseT == 2 ){
        digitalWrite(13, LOW);//Turn off light
        digitalWrite(10, LOW); //Turn off light
        digitalWrite(7, HIGH);//Turn on light

        caseT = 0;

      }//Light Arduino light and Red light OFF and turn ON Green Light 



  }
}
