#include <LiquidCrystal.h>   // Library for LCD display

// Initialize LCD
LiquidCrystal lcd(9, 8, 5, 4, 3, 2);

// Struct to hold received data
struct Packet {
  float gasConcentration;
  long timestamp; // Time since the Arduino started (seconds)
} pkt_rx;

#define BAUDRATE 9600

void setup() {
  // Serial communication for debugging
  Serial.begin(BAUDRATE);

  // Initialize Serial2 for Bluetooth communication
  Serial2.begin(BAUDRATE);

  // Initialize LCD
  lcd.begin(16, 2); // 16x2 LCD
  lcd.print("Waiting for data...");

  Serial.println("Receiver Ready!");
}

void loop() {
  // Check if data is available to read
  if (Serial2.available() >= sizeof(Packet)) {
    // Read data into the rx struct
    Serial2.readBytes((byte *)&pkt_rx, sizeof(Packet));

    // Debugging output
    Serial.print("RX: Gas (ppm)=");
    Serial.print(pkt_rx.gasConcentration);
    Serial.print(", Time (s)=");
    Serial.println(pkt_rx.timestamp);

    // Display data on the LCD
    display_on_lcd(pkt_rx.gasConcentration, pkt_rx.timestamp);
  }
}

// Function to display data on the LCD
void display_on_lcd(float ppm, long time) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Gas: ");
  lcd.print(ppm);
  lcd.print(" ppm");
  lcd.setCursor(0, 1);
  lcd.print("Time: ");
  lcd.print(time / 60);
  lcd.print("m ");
  lcd.print(time % 60);
  lcd.print("s");
}
