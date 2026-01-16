/*
Team Number: 

Yusuf Ahmedjeelani (yahme7@uic.edu)
Usman Asghar         (usagh2@uic.edu)
Rayan Athar             (ratha3@uic.edu)
Mohammad Ayesh   (mayes3@uic.edu)
CS362 (36196)
Professor McCarty
Fall 2024
Home Monitoring System

Abstract:
Our Home Monitoring System will leverage multiple Arduinos connected via 
Bluetooth to monitor CO2, motion, and thermostat levels.
Each module tracks specific environmental parameters and 
sends data to a central Arduino equipped with an LED display which 
displays the information for real-time status updates. 
Users can monitor and control each sensor module individually from 
a central control panel making the system both interactive and highly customizable.
This unique integration of various monitoring functions offers a 
comprehensive approach to home safety and environmental awareness.

*/

#include <LiquidCrystal.h>  // Library for LCD display

// LCD pin definitions
#define LCD_RS 9
#define LCD_EN 8
#define LCD_D4 5
#define LCD_D5 4
#define LCD_D6 3
#define LCD_D7 2

// Button pin
#define BUTTON_PIN 12

// Initialize LCD
LiquidCrystal lcd(LCD_RS, LCD_EN, LCD_D4, LCD_D5, LCD_D6, LCD_D7);

// Struct definitions for received data
struct DHTPacket {
  float temperature;
  float humidity;
  long timestamp;
} dhtData = { 0, 0, 0 };  // Initialize with default values

struct MQ135Packet {
  float gasConcentration;
  long timestamp;
} mq135Data = { 0, 0 };  // Initialize with default values

struct UltrasonicPacket {
  float distance;
  long timestamp;
} ultrasonicData = { 0, 0 };  // Initialize with default values

int state = 0;                           // Keeps track of the current sensor state
bool buttonPressed = false;              // Tracks if the button is pressed
unsigned long lastButtonPress = 0;       // Stores the last button press time
const unsigned long debounceDelay = 50;  // Debounce delay in milliseconds

void setup() {
  // Start Serial Monitor and hardware serial ports
  Serial.begin(9600);
  Serial1.begin(9600);  // DHT11 Bluetooth on Serial1 (pins 18, 19)
  Serial2.begin(9600);  // MQ135 Bluetooth on Serial2 (pins 16, 17)
  Serial3.begin(9600);  // Ultrasonic Bluetooth on Serial3 (pins 14, 15)

  // Initialize LCD
  lcd.begin(16, 2);
  lcd.print("Waiting for data...");

  // Initialize button pin
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  Serial.println("System Ready!");
  lcd.clear();
}

void loop() {
  // Check if button is pressed using millis for debounce
  unsigned long currentMillis = millis();
  if (digitalRead(BUTTON_PIN) == LOW) {
    if (!buttonPressed && (currentMillis - lastButtonPress > debounceDelay)) {
      buttonPressed = true;
      lastButtonPress = currentMillis;  // Update last press time
      state = (state + 1) % 3;          // Cycle through states (0, 1, 2)
      lcd.clear();
    }
  } else {
    buttonPressed = false;  // Reset button state when released
  }

  // Always listen for data from all Bluetooth modules
  readFromSerialPorts();

  // Display data on the LCD based on the current state
  displayDataOnLCD();
}

// Function to read data from Serial1, Serial2, and Serial3
void readFromSerialPorts() {
  if (Serial1.available() >= sizeof(DHTPacket)) {
    Serial1.readBytes((byte *)&dhtData, sizeof(DHTPacket));
    Serial.print("DHT TX: Temp=");
    Serial.print(dhtData.temperature);
    Serial.print("C, Humidity=");
    Serial.print(dhtData.humidity);
    Serial.print("%, Time=");
    Serial.println(dhtData.timestamp);
  }

  if (Serial2.available() >= sizeof(MQ135Packet)) {
    Serial2.readBytes((byte *)&mq135Data, sizeof(MQ135Packet));
    Serial.print("MQ135 TX: Gas=");
    Serial.print(mq135Data.gasConcentration);
    Serial.print(" ppm, Time=");
    Serial.println(mq135Data.timestamp);
  }

  if (Serial3.available() >= sizeof(UltrasonicPacket)) {
    Serial3.readBytes((byte *)&ultrasonicData, sizeof(UltrasonicPacket));
    Serial.print("Ultrasonic TX: Distance=");
    Serial.print(ultrasonicData.distance);
    Serial.print(" cm, Time=");
    Serial.println(ultrasonicData.timestamp);
  }
}

// Function to display data on the LCD based on the current state
void displayDataOnLCD() {
  switch (state) {
    case 0:  // Display DHT11 data

      lcd.setCursor(0, 0);
      lcd.print("Temp: ");
      lcd.print(dhtData.temperature);
      lcd.print("C");
      // Check temperature readings to see if they are in safe conditions
      if (dhtData.temperature > 22.0 || dhtData.temperature < 20.0) {
        lcd.setCursor(0, 1);
        lcd.print("TEMP WARNING!");

      }
      else {
        lcd.setCursor(0, 1);
        lcd.print("Humidity: ");
        lcd.print(dhtData.humidity);
        lcd.print("%");
      }
      break;

    case 1:  // Display MQ135 data
      lcd.setCursor(0, 0);
      lcd.print("Gas: ");
      lcd.print(mq135Data.gasConcentration);
      lcd.print(" ppm");
      // Check Co2 readings to see if they are in safe conditions
      if(mq135Data.gasConcentration > 1500){
        lcd.setCursor(0, 1);
        lcd.print("GAS WARNING!");
      }
      break;

    case 2:  // Display Ultrasonic data
      lcd.setCursor(0, 0);
      lcd.print("Distance:");
      lcd.print(ultrasonicData.distance);
      lcd.print(" cm");
      //Check is there is any close motion infront of sensor 
      if(ultrasonicData.distance < 30){
        lcd.setCursor(0, 1);
        lcd.print("MOTION DETECTED!");
      }
      else{
        lcd.setCursor(0, 1);
        lcd.print("                       ");
        lcd.setCursor(0, 1);
        lcd.print("ALL CLEAR");
      }
      break;
  }
}
