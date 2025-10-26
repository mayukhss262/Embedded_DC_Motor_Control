#include "ACS712.h"
#include "Arduino.h"

currentSensor::currentSensor(int pin){
    cs_pin = pin;
}

void currentSensor::init(){
    pinMode(cs_pin, INPUT);
    floating=0;
    Serial.println("cs");
}

float currentSensor::getCurr(){

    curr = analogRead(cs_pin);
    curr = (curr-floating)*5/1023.0;
    curr = (curr)/0.1;
    return abs(curr);
}

void currentSensor::calibrate()
{
  for(int i=1;i<=1000;i++)
  {
    floating=floating+analogRead(cs_pin);
  }
  floating=floating/1000.0;
}
