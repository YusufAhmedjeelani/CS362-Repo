const int buttonPin = 3; // pin for button
const int Led = 4; // pin for led
const int debounceDelay = 300;
bool ledState = LOW;
bool previousButtonState = HIGH;
unsigned long lastDebounceTime = 0; //store the last debounce time
void setup() {
  pinMode(buttonPin, INPUT); //set the button pin as input
  digitalWrite(Led, LOW);
  pinMode(Led, OUTPUT);
  Serial.begin(9600); //start serial communication
}
void loop() {
  bool buttonState = digitalRead(buttonPin); //reads current state of the button
  if (buttonState == LOW && previousButtonState == HIGH) { //check if the button was just pressed
    if (millis() - lastDebounceTime > debounceDelay) {   //check if enough time has passed since the last button press
      lastDebounceTime = millis(); //reset the debounce timer
      if (ledState == LOW) {
        ledState = HIGH;
        Serial.println('1');
      } 
      else {
        ledState = LOW;
        Serial.println('0');
      }
    }
  }
  previousButtonState = buttonState; //update previous button state
  if (Serial.available() > 0) {   //check if data has been received by serial communication
    char receivedChar = Serial.read();
    if (receivedChar == '1') { //if one is received turn led on
      ledState = HIGH;
      digitalWrite(Led, ledState);
    } 
    else if (receivedChar == '0') { //if zero is received turn led off
      ledState = LOW;
      digitalWrite(Led, ledState);
    }
  }
}