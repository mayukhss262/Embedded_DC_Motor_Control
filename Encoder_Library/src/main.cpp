#include <Arduino.h>

#include<Wire.h>
#include "encoder.h"

encoder e1;

void setup()
{
   Serial.begin(115200);
   Wire.begin();
   e1.init();
   delay(1000);
}

void loop()
{
   float val = e1.getAngle();
    Serial.print("Angle: ");
    Serial.println(val);
}
