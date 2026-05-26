#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

const int PIN_IR_ENTRANCE  = 2;   
const int PIN_IR_EXIT      = 3;   
const int PIN_LED_ENTRANCE = 4;  
const int PIN_LED_EXIT     = 5;   
const int PIN_SERVO_ENTRY  = 9;   
const int PIN_SERVO_EXIT   = 10;  

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo entryServo;
Servo exitServo;

int vehicleCount = 0;
bool lastEntryState = HIGH;
bool lastExitState = HIGH;

void setup() {
  pinMode(PIN_IR_ENTRANCE, INPUT);
  pinMode(PIN_IR_EXIT, INPUT);
  pinMode(PIN_LED_ENTRANCE, OUTPUT);
  pinMode(PIN_LED_EXIT, OUTPUT);
  
  entryServo.attach(PIN_SERVO_ENTRY);
  exitServo.attach(PIN_SERVO_EXIT);
  entryServo.write(0);
  exitServo.write(0);
  
  lcd.init();
  lcd.backlight();
  lcd.print("GOGO SMART PARK");
  delay(1500);
  lcd.clear();
  lcd.print("GOGO Smart Park");
  lcd.setCursor(0, 1);
  lcd.print("Cars Inside: 0");
}

void loop() {
  bool currentEntry = digitalRead(PIN_IR_ENTRANCE);
  bool currentExit = digitalRead(PIN_IR_EXIT);
  
  if (currentEntry == LOW && lastEntryState == HIGH) {
    vehicleCount++;
    lcd.setCursor(0, 1);
    lcd.print("Cars Inside: ");
    lcd.print(vehicleCount);
    lcd.print(" ");
    
    digitalWrite(PIN_LED_ENTRANCE, HIGH);
    entryServo.write(90);
    delay(3000);
    entryServo.write(0);
    digitalWrite(PIN_LED_ENTRANCE, LOW);
  }
  lastEntryState = currentEntry;
  
  if (currentExit == LOW && lastExitState == HIGH){
  if(vehicleCount > 0){
    vehicleCount--;
    lcd.setCursor(0, 1);
    lcd.print("Cars Inside: ");
    lcd.print(vehicleCount);
    lcd.print(" ");
    
    digitalWrite(PIN_LED_EXIT, HIGH);
    exitServo.write(90);
    delay(3000);
    exitServo.write(0);
    digitalWrite(PIN_LED_EXIT, LOW);
  }
  lastExitState = currentExit;
  
  delay(20);
  }
}
