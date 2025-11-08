#include <LiquidCrystal_I2C.h>
#include <Wire.h>
LiquidCrystal_I2C lcd(0x27, 16,2);

#define INLET_VALVE 0x00
#define ENABLE 0x01
#define DISABLE 0x00
#define OUTLET_VALVE 0x01
#define VOLUME 0x30
 

void setup() {
  // put your setup code here, to run once:
  Serial.begin(19200);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.home();
  lcd.setCursor(0,0);
  lcd.print("Volume");
}

unsigned int valueh, valuel, volume;

void loop() {
  // put your main code here, to run repeatedly:
  Serial.write(INLET_VALVE);
  Serial.write(ENABLE);

  Serial.write(VOLUME);
  while(!Serial.available());
  valueh = Serial.read();
  while(!Serial.available());
  valuel = Serial.read();
  volume = valueh << 8 | valuel;
  lcd.setCursor(0,1);
  lcd.print(volume);

/*
  Serial.write(INLET_VALVE);
  Serial.write(DISABLE);

  Serial.write(OUTLET_VALVE);
  Serial.write(ENABLE);
  delay(5000);

  Serial.write(OUTLET_VALVE);
  Serial.write(DISABLE);

*/
}