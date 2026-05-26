/*
 * Smart Parking Alignment Monitoring System - KAMU Smart City
 * Target Hardware: Arduino Uno
 * Dependencies: LiquidCrystal_I2C
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// --- PIN MAPPINGS ---
const int PIN_LINE_LEFT   = 2;  // Left Boundary Line Tracker (SEN55)
const int PIN_LINE_RIGHT  = 3;  // Right Boundary Line Tracker (SEN55)
const int PIN_LED_GREEN   = 4;  // Correct Alignment Indicator
const int PIN_LED_RED     = 5;  // Incorrect Alignment Indicator
const int PIN_BUZZER      = 6;  // Alignment Violation Alarm

// --- INSTANCES ---
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// --- STATE MANAGEMENT ---
// Track previous state to prevent clear screen flickering in loop
enum ParkingState { UNKNOWN, CORRECT, INCORRECT };
ParkingState currentSystemState = UNKNOWN;

void setup() {
  // Setup Sensor Inputs
  pinMode(PIN_LINE_LEFT, INPUT);
  pinMode(PIN_LINE_RIGHT, INPUT);
  
  // Setup Output Indicators
  pinMode(PIN_LED_GREEN, OUTPUT);
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  // Set Safe Default States
  digitalWrite(PIN_LED_GREEN, LOW);
  digitalWrite(PIN_LED_RED, LOW);
  digitalWrite(PIN_BUZZER, LOW);

  // Initialize LCD Module
  lcd.init();
  lcd.backlight();
  
  // Boot Sequence Test
  lcd.setCursor(0, 0);
  lcd.print("KAMU ALIGNMENT");
  lcd.setCursor(0, 1);
  lcd.print("MONITOR ACTIVE");
  delay(2000);
}

void loop() {
  // Read real-time alignment states from floor boundary sensors
  // HIGH = Reading Black Guide Line (Correct Alignment)
  // LOW  = Off the line / Blocked by vehicle body (Incorrect Alignment)
  bool leftSensorOnLine  = digitalRead(PIN_LINE_LEFT);
  bool rightSensorOnLine = digitalRead(PIN_LINE_RIGHT);

  // --- ALIGNMENT EVALUATION LOGIC ---
  if (leftSensorOnLine == HIGH && rightSensorOnLine == HIGH) {
    // Condition A: Both sensors securely register the guide lines
    if (currentSystemState != CORRECT) {
      triggerCorrectState();
    }
  } 
  else {
    // Condition B: One or both sensors have lost line contact
    if (currentSystemState != INCORRECT) {
      triggerViolationState();
    }
  }

  delay(100); // 10Hz polling rate is optimal for structural stability
}

// --- HARDWARE STATE TRANSITIONS ---

void triggerCorrectState() {
  currentSystemState = CORRECT;
  
  // Update Signage 
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" KAMU Smart City");
  lcd.setCursor(0, 1);
  lcd.print("Parking Correct ");
  
  // Adjust Indicators
  digitalWrite(PIN_LED_GREEN, HIGH);
  digitalWrite(PIN_LED_RED, LOW);
  digitalWrite(PIN_BUZZER, LOW); // Silence Alarm
}

void triggerViolationState() {
  currentSystemState = INCORRECT;
  
  // Update Signage
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ALARM: ALIGN ERR");
  lcd.setCursor(0, 1);
  lcd.print("Incorrect Park  ");
  
  // Adjust Indicators
  digitalWrite(PIN_LED_GREEN, LOW);
  digitalWrite(PIN_LED_RED, HIGH);
  digitalWrite(PIN_BUZZER, HIGH); // Sound Alarm Continuous
}
