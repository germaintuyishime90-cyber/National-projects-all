#include <LiquidCrystal.h>

// LCD pins: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Define pins
#define sensorPin A0
#define buzzer1 8
#define buzzer2 9
#define ledLow 6
#define ledMid 7
#define ledHigh 10

int waterLevel = 0;

void setup() {
  pinMode(buzzer1, OUTPUT);
  pinMode(buzzer2, OUTPUT);
  pinMode(ledLow, OUTPUT);
  pinMode(ledMid, OUTPUT);
  pinMode(ledHigh, OUTPUT);

  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Water Level Sys");
  delay(2000);
  lcd.clear();

  Serial.begin(9600);
}

void loop() {
  waterLevel = analogRead(sensorPin); // Read water level sensor
  Serial.println(waterLevel);

  lcd.setCursor(0, 0);
  lcd.print("Level: ");
  lcd.print(waterLevel);

  // Reset outputs
  digitalWrite(buzzer1, LOW);
  digitalWrite(buzzer2, LOW);
  digitalWrite(ledLow, LOW);
  digitalWrite(ledMid, LOW);
  digitalWrite(ledHigh, LOW);

  // Thresholds (adjust based on sensor calibration)
  if (waterLevel < 300) {
    lcd.setCursor(0, 1);
    lcd.print("LOW            ");
    digitalWrite(ledLow, HIGH);
  } else if (waterLevel >= 300 && waterLevel < 700) {
    lcd.setCursor(0, 1);
    lcd.print("MEDIUM         ");
    digitalWrite(ledMid, HIGH);
    digitalWrite(buzzer1, HIGH); // Warning buzzer
  } else {
    lcd.setCursor(0, 1);
    lcd.print("HIGH           ");
    digitalWrite(ledHigh, HIGH);
    digitalWrite(buzzer2, HIGH); // Critical buzzer
  }

  delay(1000);
}
