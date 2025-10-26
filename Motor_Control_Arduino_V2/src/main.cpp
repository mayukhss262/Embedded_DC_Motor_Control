#include <Arduino.h>
#include "driver_arduino.h"
#include "encoder_arduino.h"
#include "motorcontrol_arduino.h"
#include<Wire.h>

motorController c1(6, 7);
//driver d(6,7);
//float pot;

void setup()
{
  Serial.begin(115200);
  //pinMode(A0,INPUT);
  Wire.begin();
  //Serial.println("begin");
  c1.init();
  //Serial.println("init");
}

void loop()
{
  //Serial.println("loop");
 // pot=analogRead(A0);
 // pot=(pot*10000)/1024;
  //c1.seek_position(-1500, 100);
  //d.drive(100);
}
