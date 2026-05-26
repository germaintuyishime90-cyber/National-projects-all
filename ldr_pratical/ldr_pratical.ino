#include <Wire.h>
#include <LiquidCrystal_I2C.h>


LiquidCrystal_I2C lcd(0x27, 16, 2);

const int LDR_PIN = A0;   
const int led=9;  
const int THRESHOLD = 50; 

void setup() {
  pinMode(7, OUTPUT);
  pinMode(A0, INPUT);
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  
  lcd.setCursor(0, 0);
  lcd.print("LDR System");
  delay(2000);
  lcd.clear();
}

void loop() {
  int ldrValue = analogRead(LDR_PIN); 

  lcd.setCursor(0, 0);
  lcd.print("Light: ");
  lcd.print(ldrValue);
  lcd.print("   "); 

  lcd.setCursor(0, 1);
  if (ldrValue > THRESHOLD) {
    digitalWrite(led, HIGH);
    lcd.print("Relay: ON ");
  } else {
    digitalWrite(led, LOW);  
    lcd.print("Relay: OFF");
  

  delay(500); 

return;
}
}
