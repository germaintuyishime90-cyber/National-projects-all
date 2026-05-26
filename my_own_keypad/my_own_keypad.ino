#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <Wire.h>

#define pir 10
#define relay 11
const int led = 12;

int state;
LiquidCrystal_I2C lcd(0x27, 16, 2);

const byte ROWS = 4; 
const byte COLS = 3; 
char keys[ROWS][COLS] = {
  {'1','2','3'},
  {'4','5','6'},
  {'7','8','9'},
  {'*','0','#'}
};

byte rowPins[ROWS] = {9, 8, 7, 6}; 
byte colPins[COLS] = {5, 4, 3}; 

String password = "123"; // Set your password here
String input = "";

Keypad myKeypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

void setup() {
  lcd.init();
  lcd.backlight();
  pinMode(pir, INPUT);
  pinMode(relay, OUTPUT);
  pinMode(led, OUTPUT);
  
  lcd.setCursor(0, 0);
  lcd.print("SYSTEM READY...");
  delay(2000);
  lcd.clear();
}

void loop() {
  state = digitalRead(pir);
  char key = myKeypad.getKey();

  if (key) {
    if (key == '#') {
      // Check password when # is pressed
      if (input == password) {
        lcd.clear();
        lcd.print("ACCESS GRANTED");
        digitalWrite(relay, HIGH);
        digitalWrite(led, HIGH);
        delay(3000);
        digitalWrite(relay, LOW);
        digitalWrite(led, LOW);
      } else {
        lcd.clear();
        lcd.print("WRONG PASSWORD");
        delay(2000);
      }
      input = ""; // Clear input after checking
      lcd.clear();
    } else {
      input += key; // Add pressed key to string
      lcd.setCursor(0, 0);
      lcd.print("Enter Code:");
      lcd.setCursor(0, 1);
      lcd.print(input); // Show what is being typed
    }
  }

  // Motion Detection logic (Only updates if not typing)
  if (input == "" && state == HIGH) {
    lcd.setCursor(0,0);
    lcd.print("MOTION DETECTED!");
  } else if (input == "" && state == LOW) {
    lcd.setCursor(0,0);
    lcd.print("Scanning...     ");
  }
}
