
#include <LiquidCrystal_I2C.h>
#include <Wire.h>
LiquidCrystal_I2C lcd(0x27, 16,2);

void setup() {
  // put your setup code here, to run once:
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.home();
  lcd.setCursor(0,0);
  lcd.print("Temperature");
}

float temperature;
String temp;

void loop() {
  // put your main code here, to run repeatedly:
  temperature = ((analogRead(A0) * (float)5/1024) / (float)0.01);
  temp = String(temperature,2);
  lcd.setCursor(0,1);
  lcd.print(temp);
}
