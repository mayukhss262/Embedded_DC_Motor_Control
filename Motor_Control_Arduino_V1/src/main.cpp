#include <Arduino.h>

#include "driver_arduino.h"
#include "encoder_arduino.h"
#include "motorcontrol_arduino.h"
#include <Wire.h>

motorController c1(6, 4);
bool exit_var;

void setup(){
  Serial.begin(115200);
  
  Wire.begin();
  c1.init();
}

void loop(){
  exit_var = false;
  c1.seek_position(5400, 210);
  exit_var = false;
  c1.seek_position(0, 210);
}
