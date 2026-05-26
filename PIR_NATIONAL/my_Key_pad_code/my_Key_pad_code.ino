#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

// Set the LCD address to 0x27 for a 16 chars and 2 line display
LiquidCrystal_I2C lcd(0x20, 16, 2); 

const byte ROWS = 4;
const byte COLS = 3;
char keys[ROWS][COLS] = {
  {'1','2','3'}, {'4','5','6'}, {'7','8','9'}, {'*','0','#'}
};
byte rowpin[ROWS] = {9,8,7,6};
byte colspin[COLS] = {5, 4, 3};

Keypad myKeypad = Keypad(makeKeymap(keys), rowpin, colspin, ROWS, COLS);

String password = "1234";
String input = "";
const int greenLed = 12;
const int redLed = 11;

void setup() {
  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  
  lcd.init();         // Initialize the LCD
  lcd.backlight();
  lcd.setCursor(0,0);// Turn on backlight
  lcd.print("Enter Password:");
}

void loop() {
  char key = myKeypad.getKey();

  if (key) {
    if (key == '#') {
      lcd.clear();
      if (input == password) {
        lcd.print("Access Granted!");
        digitalWrite(greenLed, HIGH);
        delay(2000);
        digitalWrite(greenLed, LOW);
      } else {
        lcd.print("Access Denied!");
        digitalWrite(redLed, HIGH);
        delay(2000);
        digitalWrite(redLed, LOW);
      }
      input = "";
      lcd.clear();
      lcd.print("Enter Password:");
    } 
    else if (key == '*') {
      input = "";
      lcd.clear();
      lcd.print("Enter Password:");
    } 
    else {
      input += key;
      lcd.setCursor(input.length() - 1, 1);
      lcd.print("*"); // Mask password with asterisks
    }
  }
}
