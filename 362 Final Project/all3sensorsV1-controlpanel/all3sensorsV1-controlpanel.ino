#include <SoftwareSerial.h>  // Library for Bluetooth communication
#include <LiquidCrystal.h>   // Library for LCD display

// Pin definitions
#define RX1 3                // Bluetooth RX pin for DHT
#define TX1 2                // Bluetooth TX pin for DHT
#define RX2 5                // Bluetooth RX pin for MQ135
#define TX2 4                // Bluetooth TX pin for MQ135
#define RX3 7                // Bluetooth RX pin for Ultrasonic
#define TX3 6                // Bluetooth TX pin for Ultrasonic

// Initialize Bluetooth modules
SoftwareSerial BTSerial1(50, 51); // DHT11
SoftwareSerial BTSerial2(11, 10); // MQ135
SoftwareSerial BTSerial3(52, 53); // Ultrasonic

// Initialize LCD
LiquidCrystal lcd(9, 8, 5, 4, 3, 2);;

#define BAUDRATE 9600

// Struct definitions for each sensor
struct DHTPacket {
  float temperature;
  float humidity;
  long timestamp;
} dhtData;

struct MQ135Packet {
  float gasConcentration;
  long timestamp;
} mq135Data;

struct UltrasonicPacket {
  float distance;
  long timestamp;
} ultrasonicData;

void setup() {
  // Initialize serial monitor and Bluetooth modules
  Serial.begin(BAUDRATE);
  BTSerial1.begin(BAUDRATE); // DHT
  BTSerial2.begin(BAUDRATE); // MQ135
  BTSerial3.begin(BAUDRATE); // Ultrasonic

  // Initialize LCD
  lcd.begin(16, 2);
  lcd.print("Waiting for data...");
}

void loop() {
  // Receive data from DHT11
  if (BTSerial1.available() >= sizeof(DHTPacket)) {
    BTSerial1.readBytes((byte *)&dhtData, sizeof(DHTPacket));
    Serial.print("DHT TX: Temp=");
    Serial.print(dhtData.temperature);
    Serial.print("C, Humidity=");
    Serial.print(dhtData.humidity);
    Serial.print("%, Time=");
    Serial.println(dhtData.timestamp);
  }

  // Receive data from MQ135
  if (BTSerial2.available() >= sizeof(MQ135Packet)) {
    BTSerial2.readBytes((byte *)&mq135Data, sizeof(MQ135Packet));
    Serial.print("MQ135 TX: Gas=");
    Serial.print(mq135Data.gasConcentration);
    Serial.print(" ppm, Time=");
    Serial.println(mq135Data.timestamp);
  }

  // Receive data from Ultrasonic
  if (BTSerial3.available() >= sizeof(UltrasonicPacket)) {
    BTSerial3.readBytes((byte *)&ultrasonicData, sizeof(UltrasonicPacket));
    Serial.print("Ultrasonic TX: Distance=");
    Serial.print(ultrasonicData.distance);
    Serial.print(" cm, Time=");
    Serial.println(ultrasonicData.timestamp);
  }

  // Rotate between sensor displays every 5 seconds
  static int state = 0;
  switch (state) {
    case 0: // Display DHT data
      lcd.clear();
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
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Gas: ");
      lcd.print(mq135Data.gasConcentration);
      lcd.print(" ppm");
      break;
    case 2: // Display Ultrasonic data
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Distance: ");
      lcd.print(ultrasonicData.distance);
      lcd.print(" cm");
      break;
  }

  state = (state + 1) % 3; // Cycle through states
  delay(5000); // Wait 5 seconds before switching
}