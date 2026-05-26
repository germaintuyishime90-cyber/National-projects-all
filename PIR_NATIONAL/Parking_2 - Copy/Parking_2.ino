#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

const int PIN_IR_ENTRANCE  = 2;   
const int PIN_IR_EXIT      = 3;   
const int PIN_LED_ENTRANCE = 4;
const int PIN_LED_EXIT     = 5;
const int PIN_LED_FULL     = 6;  
const int PIN_BUZZER       = 7;  
const int PIN_SERVO_ENTRY  = 9;  
const int PIN_SERVO_EXIT   = 10; 

const int MAX_CAPACITY = 10; 
const int GATE_CLOSED = 0;   
const int GATE_OPEN   = 90;  

LiquidCrystal_I2C lcd(0x27, 16, 2); 
Servo entryServo;
Servo exitServo;

int vehicleCount = 0;
bool lastEntry = HIGH; 
bool lastExit  = HIGH;

void setup() {
  pinMode(PIN_IR_ENTRANCE, INPUT);
  pinMode(PIN_IR_EXIT, INPUT);
  pinMode(PIN_LED_ENTRANCE, OUTPUT);
  pinMode(PIN_LED_EXIT, OUTPUT);
  pinMode(PIN_LED_FULL, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  digitalWrite(PIN_LED_ENTRANCE, LOW);
  digitalWrite(PIN_LED_EXIT, LOW);
  digitalWrite(PIN_LED_FULL, LOW);
  digitalWrite(PIN_BUZZER, LOW);
  
  entryServo.attach(PIN_SERVO_ENTRY);
  exitServo.attach(PIN_SERVO_EXIT);
  entryServo.write(GATE_CLOSED);
  exitServo.write(GATE_CLOSED);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Parking System");
  lcd.setCursor(0, 1);
  lcd.print("Cars: 0/10");
  delay(1000);
}

void loop() {
  bool currentEntry = digitalRead(PIN_IR_ENTRANCE);
  bool currentExit = digitalRead(PIN_IR_EXIT);

  // Entry
  if (currentEntry == LOW && lastEntry == HIGH) {
    if (vehicleCount < MAX_CAPACITY) {
      vehicleCount++;
      
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Vehicle Entering");
      lcd.setCursor(0, 1);
      lcd.print("Cars: ");
      lcd.print(vehicleCount);
      lcd.print("/10");
      
      digitalWrite(PIN_LED_ENTRANCE, HIGH);
      entryServo.write(GATE_OPEN);
      delay(3000);
      entryServo.write(GATE_CLOSED);
      digitalWrite(PIN_LED_ENTRANCE, LOW);
    } 
    else {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("PARKING FULL!");
      lcd.setCursor(0, 1);
      lcd.print("Access Denied!");
    }
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Parking System");
    lcd.setCursor(0, 1);
    lcd.print("Cars: ");
    lcd.print(vehicleCount);
    lcd.print("/10");
  }
  lastEntry = currentEntry;

  // Exit
  if (currentExit == LOW && lastExit == HIGH) {
    if (vehicleCount > 0) {
      vehicleCount--;
      
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Vehicle Exiting");
      lcd.setCursor(0, 1);
      lcd.print("Cars: ");
      lcd.print(vehicleCount);
      lcd.print("/10");
      
      digitalWrite(PIN_LED_EXIT, HIGH);
      exitServo.write(GATE_OPEN);
      delay(3000);
      exitServo.write(GATE_CLOSED);
      digitalWrite(PIN_LED_EXIT, LOW);
    }
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Parking System");
    lcd.setCursor(0, 1);
    lcd.print("Cars: ");
    lcd.print(vehicleCount);
    lcd.print("/10");
  }
  lastExit = currentExit;
  if (vehicleCount >= MAX_CAPACITY) {
    digitalWrite(PIN_LED_FULL, HIGH);
    digitalWrite(PIN_BUZZER, HIGH);
          delay(100);
  } else {
    digitalWrite(PIN_LED_FULL, LOW);
    digitalWrite(PIN_BUZZER, LOW);
  }
  
  delay(10);
}
