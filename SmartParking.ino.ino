#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);
int entrySensor = 2;
int exitSensor = 3;
int greenLed = 4;
int yellowLed = 5;
int redLed = 6;
int buzzer = 7;
int count = 0;
int maxCars = 5;
void setup() {
  pinMode(entrySensor,INPUT);
  pinMode(exitSensor,INPUT);
  pinMode(greenLed,OUTPUT);
  pinMode(yellowLed,OUTPUT);
  pinMode(redLed,OUTPUT);
  pinMode(buzzer,OUTPUT);
  lcd.init();
  lcd.backlight();
}
void loop() {
  if(digitalRead(entrySensor)==LOW){
    count++;
    digitalWrite(greenLed,HIGH);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("CAR ENTERED");
    lcd.setCursor(0,1);
    lcd.print("TOTAL:");
    lcd.print(count);
    delay(1000);
    digitalWrite(greenLed,LOW);
  }
  if(digitalRead(exitSensor)==LOW){
    count--;
    if(count < 0){
      count = 0;
    }
    digitalWrite(yellowLed,HIGH);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("CAR EXITED");
    lcd.setCursor(0,1);
    lcd.print("TOTAL:");
    lcd.print(count);
    delay(1000);
    digitalWrite(yellowLed,LOW);
  }
  if(count >= maxCars){
    digitalWrite(redLed,HIGH);
    digitalWrite(buzzer,HIGH);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("PARKING FULL");
  }else{
    digitalWrite(redLed,LOW);
    digitalWrite(buzzer,LOW);
  }
}
