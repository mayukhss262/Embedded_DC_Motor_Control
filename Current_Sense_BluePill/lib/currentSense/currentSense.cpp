#include "currentSense.h"
#include "Arduino.h"

currentSense::currentSense(int pin){
    cs_pin = pin;
}

void currentSense::init(){
    pinMode(cs_pin, INPUT_ANALOG);
    floating=0;
}

float currentSense::getCurr(){

    curr = analogRead(cs_pin);
    curr = (curr-floating)*5/4095.0;
    curr = (curr)/0.1;
    return curr;
}

void currentSense::calibrate()
{
  for(int i=1;i<=100;i++)
  {
    floating=floating+analogRead(cs_pin);
  }
  floating=floating/100.0;
}
