#include <Arduino.h>
#include "driver_bluepill.h"
#include "encoder_bluepill_multiplexer.h"
#include "motorcontrol_bluepill.h"
#include<Wire.h>

motorController c1(PA8, PB12, 1);
HardwareTimer timer_2(2);
volatile float pot;

void setup()
{
  //Serial.begin(115200);
  Wire.begin();
  pinMode(PA0,INPUT_ANALOG);
  c1.init();
  timer_2.pause();
  timer_2.setPeriod(1000);
  timer_2.setMode(2, TIMER_OUTPUT_COMPARE);
  timer_2.setCompare(2,1);
  timer_2.attachInterrupt(2,handler);
  timer_2.refresh();
  timer_2.resume();
}

void loop()
{
}

void handler()
{
  //pot=analogRead(PA0);
  //pot=(pot/4095.0)*5400.0;
  c1.seek_position(5400,20000);
  //c1.d.drive(20000);
  //c1.updateState();
  //c1.filter_position();
}
