#include <LiquidCrystal.h>

// ---------- Ultrasonic Sensor (HC-SR04) ----------
const int trigPin = 26;
const int echoPin = 25;

// Function to read distance in centimeters
float readDistanceCm() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Wait for echo signal (timeout 30ms ~ max 5m distance)
  unsigned long us = pulseIn(echoPin, HIGH, 30000);
  if (us == 0) return -1; // No echo detected (out of range)

  // Convert time to distance (cm)
  return us / 29.0 / 2.0;
}

// ---------- LCD (HD44780 16x2, 4-bit mode) ----------
// LCD pins: RS, E, D4, D5, D6, D7
const int lcdRS = 23;
const int lcdE  = 22;
const int lcdD4 = 21;
const int lcdD5 = 19;
const int lcdD6 = 18;
const int lcdD7 = 17;

LiquidCrystal lcd(lcdRS, lcdE, lcdD4, lcdD5, lcdD6, lcdD7);

unsigned long lastMs = 0;

void setup() {
  Serial.begin(115200);

  // Configure ultrasonic sensor pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Initialize LCD
  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Distance (cm):");
}

void loop() {
  // Update distance every 200 ms
  if (millis() - lastMs >= 200) {
    lastMs = millis();

    float d = readDistanceCm();

    // Clear second line
    lcd.setCursor(0, 1);
    lcd.print("                ");

    lcd.setCursor(0, 1);

    if (d < 0) {
      // Out of measurable range
      lcd.print("Out of range");
      Serial.println("Distance: -1 (out of range)");
    } else {
      // Print distance with two decimal places
      lcd.print(d, 2);
      lcd.print(" cm");

      Serial.print("Distance: ");
      Serial.print(d, 2);
      Serial.println(" cm");
    }
  }
}
