int lightState = LOW; // Start with the light off
int buttonState;
int lastButtonState = LOW; // Track the previous state to detect changes

void setup() {
    pinMode(3, INPUT); // Button
    pinMode(4, OUTPUT); // Light
}

void loop() {
    buttonState = digitalRead(3); // Read the state of the button

    // Check if the button state has changed from the previous state
    if (buttonState == HIGH && lastButtonState == LOW) {
        // Toggle the light state
        lightState = !lightState;
        digitalWrite(4, lightState); // Set the light to the new state
    }

    // Update the last button state
    lastButtonState = buttonState;
}
