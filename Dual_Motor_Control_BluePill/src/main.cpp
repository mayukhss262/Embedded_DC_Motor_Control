#include <Arduino.h>

#include "driver_bluepill.h"
#include "encoder_bluepill_multiplexer.h"
#include "motorcontrol_bluepill.h"
#include<Wire.h>

motorController c1(PA8, PB12, PA0, 1);
motorController c2(PB8, PB15, PA0, 0);
HardwareTimer timer_3(TIM3);
volatile float pot_1;
volatile float pot_2;

void setup()
{
  Serial.begin(115200);
  Wire.begin();
  pinMode(PA2, INPUT_ANALOG);
  pinMode(PA1, INPUT_ANALOG);
  c1.init();
  c2.init();
  
  timer_3.pause();
  timer_3.setPrescaleFactor(5);
  timer_3.setOverflow(36000);
  //timer_3.setPeriod(2000);
  timer_3.setMode(1, TIMER_OUTPUT_COMPARE);
  timer_3.setCaptureCompare(1,1);
  timer_3.attachInterrupt(1,handler);
  timer_3.refresh();
  timer_3.resume();

}

void loop()
{
}

void handler()
{
  //c1.seek_current(4.7,'c');
  
  pot_1=analogRead(PA1);
  pot_1=(pot_1/4095.0)*5400.0;
  pot_2=analogRead(PA2);
  pot_2=(pot_2/4095.0)*5400;
  
  c1.seek_position(pot_1,30000);
  c2.seek_position(pot_2,30000);
  //Serial.println(target_2);
  //c1.d.drive(20000);
  //c1.updateState();
  //c1.filter_current();
}
