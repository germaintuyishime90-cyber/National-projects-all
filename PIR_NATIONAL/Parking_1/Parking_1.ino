#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

const int PIN_IR_ENTRANCE  = 2;   
const int PIN_IR_EXIT      = 3;   
const int PIN_LED_ENTRANCE = 4;  
const int PIN_LED_EXIT     = 5;   
const int PIN_SERVO_ENTRY  = 9;   
const int PIN_SERVO_EXIT   = 10;  

const int GATE_CLOSED_ANGLE = 0;   
const int GATE_OPEN_ANGLE   = 90;  
const unsigned long GATE_DELAY = 3000; 

LiquidCrystal_I2C lcd(0x27, 16, 2); // Change address to 0x3F if 0x27 fails
Servo entryServo;
Servo exitServo;

int vehicleCount = 0;


bool lastEntrySensorState = HIGH; 
bool lastExitSensorState  = HIGH;
void setup() {
  
  pinMode(PIN_IR_ENTRANCE, INPUT);
  pinMode(PIN_IR_EXIT, INPUT);
  pinMode(PIN_LED_ENTRANCE, OUTPUT);
  pinMode(PIN_LED_EXIT, OUTPUT);

  digitalWrite(PIN_LED_ENTRANCE, LOW);
  digitalWrite(PIN_LED_EXIT, LOW);
  
  entryServo.attach(9);
  exitServo.attach(10);
  entryServo.write(0);
  exitServo.write(0);

  lcd.init();
  lcd.backlight();
  
  lcd.setCursor(0, 0);
  lcd.print("GOGO SMART PARK");
  lcd.setCursor(0, 1);
  lcd.print("INITIALIZING...");
  delay(1500);
  
  updateDisplay();
}

void loop() {
  
  bool currentEntryState = digitalRead(2);
  bool currentExitState  = digitalRead(3);
  
  if (currentEntryState == LOW && lastEntrySensorState == HIGH) {
    vehicleCount++; // Add car
    updateDisplay();
    operateGate(entryServo, PIN_LED_ENTRANCE);
  }
  lastEntrySensorState = currentEntryState;

  // --- Check Exit Gate ---
  if (currentExitState == LOW && lastExitSensorState == HIGH) {
    if (vehicleCount > 0) {
      vehicleCount--; 
    }
    updateDisplay();
    operateGate(exitServo, PIN_LED_EXIT);
  }
  lastExitSensorState = currentExitState;
  
  delay(20); 
}

void operateGate(Servo &selectedServo, int ledPin) {
  digitalWrite(ledPin, HIGH);          
  selectedServo.write(GATE_OPEN_ANGLE); 
  
  delay(GATE_DELAY);                   
  
  selectedServo.write(GATE_CLOSED_ANGLE); 
  digitalWrite(ledPin, LOW);           
}

void updateDisplay() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("GOGO Smart Park");
  lcd.setCursor(0, 1);
  lcd.print("Cars Inside: ");
  lcd.print(vehicleCount);
}
