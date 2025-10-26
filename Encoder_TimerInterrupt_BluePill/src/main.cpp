#include <Arduino.h>

#include <Wire.h>
#include "encoder.h"
 
encoder e;
HardwareTimer timer_1(TIM1);

void handler();

void setup() 
{
  Serial.begin(115200);
  pinMode(PB10,OUTPUT);
  Wire.begin();
  e.init();
  timer_1.pause();
  timer_1.setPrescaleFactor(7200);
  timer_1.setOverflow(10000);
  timer_1.setMode(1, TIMER_OUTPUT_COMPARE);
  timer_1.setCaptureCompare(1,10000);
  timer_1.attachInterrupt(1,handler);
  timer_1.refresh();
  timer_1.resume();
}

void loop()
{
}

void handler()
{
    float angle_1 = e.getAngle();
    //Serial.println(angle_1);
    if(angle_1>180)
    {
      digitalWrite(PB10,HIGH);
    }
    else
    {
        digitalWrite(PB10,LOW);
    }
}
