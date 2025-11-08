#define BLYNK_TEMPLATE_ID "TMPL34icQtRcG"
#define BLYNK_TEMPLATE_NAME "Home Automation"
#define BLYNK_AUTH_TOKEN "LV3iQirUdW68E60zhZ1vg12Llt0VaUmT"
#include <SPI.h>
#include <Ethernet.h>
#include <BlynkSimpleEthernet.h>

//--------------------------------------------------------------

#ifndef MAIN_H
#define MAIN_H


#define ON    1
#define OFF   0

#define TEMPERATURE_GAUGE       V3
#define COOLER_V_PIN            V2 //virtual pins
#define HEATER_V_PIN            V0
#define WATER_VOL_GAUGE         V1
#define INLET_V_PIN             V4
#define OUTLET_V_PIN            V5
#define BLYNK_TERMINAL_V_PIN    V6


#endif

//-------------------------------------------


#ifndef LDR_H
#define LDR_H
#define LDR_SENSOR       A1
#define GARDEN_LIGHT     3
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

void init_ldr(void);
void brightness_control(void);

#endif
#include "Arduino.h"

//----------------------------------------------------

#ifndef TEMPERATURE_SYSTEM_H
#define TEMPERATURE_SYSTEM_H
#define HEATER                5
#define COOLER                4
#define TEMPERATURE_SENSOR    A0

float read_temperature(void);
void init_temperature_system(void);
void cooler_control(bool control);
void heater_control(bool control);
#endif

char auth[] = BLYNK_AUTH_TOKEN;
bool heater_sw,inlet_sw,outlet_sw, cooler_sw;
unsigned int tank_volume;
BlynkTimer timer;
//-------------------------------------------

#ifndef SERIAL_TANK_H
#define SERIAL_TANK_H


//input digital
#define INLET_VALVE  0x00
#define OUTLET_VALVE 0x01

//sensors digital
#define HIGH_FLOAT 0x10
#define LOW_FLOAT  0x11

//sensor analog
#define VOLUME 0x30

#define   ENABLE  0x01
#define   DISABLE 0x00

void init_serial_tank(void);
void enable_inlet(void);
void enable_outlet(void);
void disable_inlet(void);
void disable_outlet(void);
unsigned int volume(void);

#endif

//-----------------------------------------------------

void init_ldr(void)
{
   pinMode(GARDEN_LIGHT, OUTPUT);
   
}
unsigned int Light_intensity, duty;

void brightness_control(void)
{
  Light_intensity = analogRead(LDR_SENSOR);
  duty = 255-(Light_intensity/4);
  analogWrite(GARDEN_LIGHT,duty);
  delay(100);
}

//--------------------------------------------
BLYNK_WRITE(COOLER_V_PIN)
{
  cooler_sw = param.asInt();
  cooler_control(cooler_sw);
  if (cooler_sw)
  {
    lcd.setCursor(8,0);
    lcd.print("clr on");
  }
  else
  {
    lcd.setCursor(8,0);
    lcd.print("clr off");
  }
}
/*To turn ON and OFF heater based virtual PIN value*/
BLYNK_WRITE(HEATER_V_PIN )
{
  heater_sw = param.asInt();
  heater_control(heater_sw);
  if (heater_sw)
  {
    lcd.setCursor(8,0);
    lcd.print("Htr on");
  }
  else
  {
    lcd.setCursor(8,0);
    lcd.print("Htr off");
  }
}

void update_temperature_reading()
{
  // You can send any value at any time.
  // Please don't send more that 10 values per second.
  Blynk.virtualWrite(TEMPERATURE_GAUGE, read_temperature());
  Blynk.virtualWrite(WATER_VOL_GAUGE, volume());
}

/*To turn off the heater if the temperature raises above 35 deg C*/
void handle_temp(void)
{
  if(read_temperature()>(float)35 && heater_sw)
  {
    heater_sw = 0;
    heater_control(0);
    Blynk.virtualWrite(HEATER_V_PIN,0);
    lcd.setCursor(6,0);
    lcd.print("Htr off");
  }
}

float temperature;
void init_temperature_system(void)
{
    pinMode(HEATER, OUTPUT);
    pinMode(COOLER, OUTPUT);
    
}

float read_temperature(void)
{
   temperature = (((analogRead(A0) * (float)5/1024)) / (float)0.01);
   return temperature;
}

void cooler_control(bool control)
{
   if (control)
   {
      digitalWrite(COOLER,1);
   }
   else
   {
      digitalWrite(COOLER,0);
   }
}
void heater_control(bool control)
{
    if (control)
   {
      digitalWrite(HEATER,1);
   }
   else
   {
      digitalWrite(HEATER,0);
   }
}


//------------------------------------------------------------

BLYNK_WRITE(INLET_V_PIN)
{
  inlet_sw = param.asInt();
  if(inlet_sw)
  {
      enable_inlet();
      lcd.setCursor(7,1);
      lcd.print("inlet on");
  }
  else
  {
      disable_inlet();
      lcd.setCursor(7,1);
      lcd.print("inlet off");
  }
}
/*To turn ON and OFF outlet value based virtual switch value*/
BLYNK_WRITE(OUTLET_V_PIN)
{
  outlet_sw = param.asInt();
  if(outlet_sw)
  {
      enable_outlet();
      lcd.setCursor(7,1);
      lcd.print("outlet on");
  }
  else
  {
      disable_outlet();
      lcd.setCursor(7,1);
      lcd.print("outlet off");
  }
}


unsigned int vol;
unsigned char valueh, valuel;

void init_serial_tank(void) 
{
    Serial.begin(19200);
    Serial.write(0xFF); //sincroniza comunicação
    Serial.write(0xFF);
    Serial.write(0xFF);   
}

unsigned int volume(void)
{
    Serial.write(VOLUME);
    while(!Serial.available());
    valueh = Serial.read();
    while(!Serial.available());
    valuel = Serial.read();
    vol = valueh << 8 | valuel;
    return vol;
}
void enable_inlet(void)
{
    Serial.write(INLET_VALVE);
    Serial.write(ENABLE);
}  
void disable_inlet(void)
{
    Serial.write(INLET_VALVE);
    Serial.write(DISABLE);
}  
void enable_outlet(void)
{  
    Serial.write(OUTLET_VALVE);
    Serial.write(ENABLE);
}
void disable_outlet(void)
{  
    Serial.write(OUTLET_VALVE);
    Serial.write(DISABLE);
}

void handle_tank(void)
{
  if(volume()<2000 && (inlet_sw ==0))
  {
    inlet_sw = 1;
    enable_inlet();
    Blynk.virtualWrite(INLET_V_PIN,1);
    lcd.setCursor(7,1);
    lcd.print("inlet on");
  }
  

}

//---------------------------------------------------------

void setup(void)
{
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.home();
  lcd.setCursor(0,0);
  lcd.print("home auto proj");
  delay(1000);
  lcd.clear();

  init_ldr();
  Blynk.begin(BLYNK_AUTH_TOKEN);
   init_temperature_system();
  init_serial_tank();
  timer.setInterval(1000, update_temperature_reading);
}

float temper;
unsigned int volu;
void loop(void) 
{
   Blynk.run();
   timer.run();
  brightness_control();
  temper = read_temperature();
  handle_temp();
  lcd.setCursor(0,0);
  lcd.print(temper);
   handle_tank();
   volu = volume();
   lcd.setCursor(0,1);
   lcd.print(volu);
}