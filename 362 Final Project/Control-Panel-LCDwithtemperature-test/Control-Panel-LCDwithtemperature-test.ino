#include <SoftwareSerial.h>  // Library for Bluetooth communication
#include <LiquidCrystal.h>   // Library for LCD display

// Pin definitions
#define RX 51             // Bluetooth RX pin
#define TX 50               // Bluetooth TX pin

// Initialize Bluetooth module
SoftwareSerial BTSerial(50, 51); // (RX, TX)

// Initialize LCD
LiquidCrystal lcd(9, 8, 5, 4, 3, 2);;

// Struct to hold received data
struct Packet {
  float temperature;
  float humidity;
  long timestamp; // Time since the Arduino started (seconds)
} pkt_rx;

#define BAUDRATE 9600

void setup() {
  // Serial communication for debugging
  Serial.begin(BAUDRATE);

  // Initialize Bluetooth communication
  BTSerial.begin(BAUDRATE);

  // Initialize LCD
  lcd.begin(16, 2); // 16x2 LCD
  lcd.print("Waiting for data...");

  Serial.println("Receiver Ready!");
}

void loop() {
  // Check if data is available to read
  if (BTSerial.available() >= sizeof(Packet)) {
    // Read data into the rx struct
    BTSerial.readBytes((byte *)&pkt_rx, sizeof(Packet));

    // Debugging output
    Serial.print("\nRX: Temp=");
    Serial.print(pkt_rx.temperature);
    Serial.print("C, Humidity=");
    Serial.print(pkt_rx.humidity);


    // Display data on the LCD
    display_on_lcd(pkt_rx.temperature, pkt_rx.humidity, pkt_rx.timestamp);
  }
}

// Function to display data on the LCD
void display_on_lcd(float temperature, float humidity, long time) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature);
  lcd.print("C");
  lcd.setCursor(0, 1);
  lcd.print("Hum: ");
  lcd.print(humidity);
  lcd.print("%");
}