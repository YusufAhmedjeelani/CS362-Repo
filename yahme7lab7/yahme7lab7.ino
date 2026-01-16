const int BUTTON_PIN = 3;      // Pin for button
const int LED_PIN = 4;         // Pin for LED
const int DEBOUNCE_DELAY = 400;

bool ledState = LOW;
bool previousButtonState = HIGH;
unsigned long lastDebounceTime = 0; // Stores the last debounce time

void setup() {
  pinMode(BUTTON_PIN, INPUT);       // Set button pin as input
  pinMode(LED_PIN, OUTPUT);         // Set LED pin as output
  digitalWrite(LED_PIN, LOW);       // Initialize LED to off
  Serial.begin(9600);               // Start serial communication
}

void loop() {
  bool buttonState = digitalRead(BUTTON_PIN);  // Read the current state of the button

  // Check if the button was just pressed and enough time has passed for debounce
  if (buttonState == LOW && previousButtonState == HIGH && (millis() - lastDebounceTime > DEBOUNCE_DELAY)) {
    lastDebounceTime = millis();  // Reset the debounce timer

    // If LED is HIGH, turn it LOW; otherwise, turn it HIGH
    if (ledState == HIGH) {
    
      Serial.println('0');
    } else {
      
      Serial.println('1');
    }
   
  }//Check that the button has not been pressed

  previousButtonState = buttonState;  // Update the previous button state

  // Check for serial input and set LED state accordingly
  if (Serial.available() > 0) {
    char receivedChar = Serial.read();
    if (receivedChar == '1') {
      ledState = HIGH;
    } else if (receivedChar == '0') {
      ledState = LOW;
    }
    digitalWrite(LED_PIN, ledState);  // Update LED based on serial input
  }
}
