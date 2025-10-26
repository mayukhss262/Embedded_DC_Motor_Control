#include <Arduino.h>

#include "currentSense.h"

currentSense cs1(PA0);

void setup() {
  // put your setup code here, to run once:
  cs1.init();
  cs1.calibrate();
  Serial.begin(115200);
}

void loop() {
  // put your main code here, to run repeatedly:
  float i = cs1.getCurr();
  Serial.println(i);
  delay(100);
}