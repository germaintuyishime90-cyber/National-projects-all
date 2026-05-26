#include<LiquidCrystal.h>
int PIRsensor =8;
#define relay 7

LiquidCrystal lcd(12,11,5,4,3,2);
int pirstate;

void setup(){
  pinMode(8,INPUT);
 
  pinMode(7,OUTPUT);
  lcd.setCursor(0,0);
  lcd.print("MOTION SYSTEM");
  
  delay(2000);
  lcd.clear();
}
 void loop(){
  pirstate=digitalRead(8);
  lcd.setCursor(0,0);
  if(isnan(pirstate)){
    lcd.print("sensor error");
   
  }
  if(pirstate==HIGH){
    lcd.print(pirstate);
   
   
    lcd.setCursor(0,0);
    lcd.print("MOTION");
    
     lcd.setCursor(0,1);
     lcd.print("LED:ON");
    
    digitalWrite(relay,HIGH);
    delay(2000);
  }else if(pirstate==LOW){
    lcd.print(pirstate);
    
    lcd.setCursor(0,0);
   
    lcd.setCursor(0,1);
    lcd.print(" no: MOTION");
    
    lcd.print("LED:OFF");
    digitalWrite(relay,LOW);
    delay(10000);
  }
  
 }
