//ALL 3 work
#include <LiquidCrystal.h> // Library for LCD display

// LCD pin definitions
#define LCD_RS 9
#define LCD_EN 8
#define LCD_D4 5
#define LCD_D5 4
#define LCD_D6 3
#define LCD_D7 2

// Initialize LCD
LiquidCrystal lcd(LCD_RS, LCD_EN, LCD_D4, LCD_D5, LCD_D6, LCD_D7);

// Struct definitions for received data
struct DHTPacket {
  float temperature;
  float humidity;
  long timestamp;
} dhtData = {0, 0, 0}; // Initialize with default values

struct MQ135Packet {
  float gasConcentration;
  long timestamp;
} mq135Data = {0, 0}; // Initialize with default values

struct UltrasonicPacket {
  float distance;
  long timestamp;
} ultrasonicData = {0, 0}; // Initialize with default values

// Timing variables
unsigned long previousMillis = 0; // Store the last time a state was updated
const unsigned long interval = 5000; // 5 seconds interval
int state = 0; // Keeps track of the current sensor state

void setup() {
  // Start Serial Monitor and hardware serial ports
  Serial.begin(9600);
  Serial1.begin(9600); // DHT11 Bluetooth on Serial1 (pins 18, 19)
  Serial2.begin(9600); // MQ135 Bluetooth on Serial2 (pins 16, 17)
  Serial3.begin(9600); // Ultrasonic Bluetooth on Serial3 (pins 14, 15)

  // Initialize LCD
  lcd.begin(16, 2);
  lcd.print("Waiting for data...");

  Serial.println("System Ready!");
}

void loop() {
  // Get the current time
  unsigned long currentMillis = millis();

  // Check if it's time to update the state
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis; // Update the time for the last state change

    // Switch to the next sensor state
    state = (state + 1) % 3; // Cycle through states (0, 1, 2)
    lcd.clear(); // Clear the LCD for the next data display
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
    case 0: // Display DHT11 data
      lcd.setCursor(0, 0);
      lcd.print("Temp: ");
      lcd.print(dhtData.temperature);
      lcd.print("C");
      lcd.setCursor(0, 1);
      lcd.print("Humidity: ");
      lcd.print(dhtData.humidity);
      lcd.print("%");
      break;

    case 1: // Display MQ135 data
      lcd.setCursor(0, 0);
      lcd.print("Gas: ");
      lcd.print(mq135Data.gasConcentration);
      lcd.print(" ppm");
      break;

    case 2: // Display Ultrasonic data
      lcd.setCursor(0, 0);
      lcd.print("Distance: ");
      lcd.print(ultrasonicData.distance);
      lcd.print(" cm");
      break;
  }
}
