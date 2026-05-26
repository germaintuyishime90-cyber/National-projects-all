#include <Wire.h>
#include <LiquidCrystal.h>
LiquidCrystal lcd(33,35,39,40,41,42);
const int mq135Pin = A0;
const int relayPin = 47;
int sensorValue = 0;
int gasPercent = 0;
void setup() {
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, LOW); 
  
Serial.begin(9600);
 lcd.setCursor(0, 0);
  lcd.print("Oxygen system");
  delay(2000);
  lcd.clear();
}

void loop() {
   sensorValue = analogRead(mq135Pin);
gasPercent = map(sensorValue, 0, 1023, 0, 100);
lcd.setCursor(0, 0);
  lcd.print("Gas: ");
  lcd.print(gasPercent);
  lcd.print(" %   ");
 lcd.setCursor(0, 1);
  if (gasPercent > 13) {
    digitalWrite(relayPin, HIGH); 
    lcd.print("LAMP: ON  ");
  } else {
    digitalWrite(relayPin, LOW); 
    lcd.print("LAMP: OFF ");
  }
  Serial.print("Raw: ");
  Serial.print(sensorValue);
  Serial.print(" | Percent: ");
  Serial.println(gasPercent);
delay(1000);
}
