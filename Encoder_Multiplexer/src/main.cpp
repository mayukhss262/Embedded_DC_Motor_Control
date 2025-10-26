#include <Arduino.h>

#include<Wire.h>
#include "encoder_multiplexer.h"



encoder e1(7);
//encoder e2(1);
float angle1;
float angle2;

void setup()
{
   Serial.begin(115200);
   Wire.begin();
   e1.init();
   //e2.init();
   //pinMode(A2,INPUT);
   //pinMode(A3,INPUT);
}



void loop()
{
   /*
   angle1 = analogRead(A2);
   angle2 = analogRead(A3);
   angle1 = (angle1/1024.0)*1800.0;
   angle2 = (angle2/1024.0)*1600.0;
   */
   float val = e1.getAngle();
   //float val2 = e2.getAngle();
   /*
    Serial.print("Angle1: ");
    Serial.print(angle1);
    Serial.print(" Angle2 : ");
    Serial.print(angle2);
    */

    Serial.print(" M1: ");
    Serial.println(val);
    //Serial.print(" M2 : ");
    //Serial.println(val2);
}

