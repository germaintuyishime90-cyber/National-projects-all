#include<LiquidCrystal_I2C.h>
#include<Wire.h>
#include<Keypad.h>
#include<Servo.h>
#define ledred 12
#define ledgreen 13
#define speaker 11
#define Servopin 10
const byte ROWS=4;
const byte COLS=3;
char keys[ROWS][COLS]={
  {'1','2','3'},{'4','5','6'},{'7','8','9'},{'*','0','#'}
};

byte rowpin[ROWS]={9,8,7,6};
byte colpin[COLS]={5,4,3};

Keypad mykeypad=Keypad(makeKeymap(keys),rowpin,colpin,ROWS,COLS);

String password="12345";
String input="";
LiquidCrystal_I2C lcd(0x27,16,2);
Servo myServo;

void setup(){
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  myServo.attach(10);
  pinMode(13,OUTPUT);
  pinMode(11,OUTPUT);
  pinMode(12,OUTPUT);
  lcd.print("HOME SECURITY SYSTEM");
  delay(2000);
  resetSystem();
  lcd.clear();
}

void loop(){
  //myServo=digitalRead(13);
  char key=mykeypad.getKey();
  if(key){
    if(key=='#'){
      checkpassword();
      
    }
    else if(key=='*'){
      resetSystem();
    }else{
      input+=key;
      
      lcd.setCursor(input.length()-1,1);
      lcd.print('*');
    }
  }
}
void checkpassword(){
  lcd.clear();
  
  if(input==password){
    lcd.setCursor(0,0);
    lcd.print("ACCESS DENIED");
    lcd.setCursor(0,1);
    lcd.print("door open");
    digitalWrite(ledgreen,HIGH);
    myServo.write(90);
    delay(150000);
    lcd.clear();
    lcd.setCursor(0,1);
     lcd.print("ENTER PASSWORD");
    digitalWrite(ledgreen,LOW);
    myServo.write(0);
    delay(5000);
  } 
  else{
    lcd.setCursor(0,0);
    lcd.print("HAS NO ACCESS");
    digitalWrite(ledred,HIGH);
    lcd.setCursor(0,1);
    digitalWrite(speaker,HIGH);
    lcd.print("door close");
    delay(2000);
     lcd.print("WRONG PASSWORD");
    digitalWrite(ledred,LOW);
    digitalWrite(speaker,LOW);
  }
  resetSystem();
}

void resetSystem(){
  input= "";
  lcd.clear();
  lcd.setCursor(0,0);
 // lcd.print("re-enter pin");
}
