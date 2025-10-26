#include <Arduino.h>

#include<Wire.h>
#include <SoftWire.h>
#include <AsyncDelay.h>

void setup(){

    
  Serial.begin(115200);
  Serial.println("p0");
  Wire.begin();
  Serial.println("p1");
  //Wire.setClock(800000L);
  Serial.println("p2");

}

void loop(){

    char c;

    Wire.beginTransmission(0x36);
    Wire.write(0x0B);
    Wire.endTransmission();
    Wire.requestFrom(0x36, 1);

    while(Wire.available() == 0);
    c = Wire.read();

    Serial.print("HIGH:");

    if(c&(1<<3)) Serial.print(1);
    else Serial.print(0);

    Serial.print("   LOW:");

    if(c&(1<<4)) Serial.print(1);
    else Serial.print(0);

    Serial.print("   DETECTED:");

    if(c&(1<<5)) Serial.print(1);
    else Serial.print(0);

    Wire.beginTransmission(0x36);
    Wire.write(0x0D);
    Wire.endTransmission();
    Wire.requestFrom(0x36, 1);

    while(Wire.available() == 0);
    int rawLOW = Wire.read();

    Serial.print("   RAW LOW:");
    Serial.print(rawLOW);

    Wire.beginTransmission(0x36);
    Wire.write(0x0C);
    Wire.endTransmission();
    Wire.requestFrom(0x36, 1);

    while(Wire.available() == 0);
    int rawHIGH = Wire.read();

    rawHIGH = rawHIGH<<8;

    Serial.print("   RAW HIGH:");
    Serial.print(rawHIGH);


    int rawAngle = rawHIGH|rawLOW;

    Serial.print("   RAW ANGLE:");
    Serial.print(rawAngle);

    float degAngle = rawAngle*(360.0/4095);
    
    /*if(rawAngle>2000)
    {
      digitalWrite(PC13,HIGH);
    }
    else
    {
      digitalWrite(PC13,LOW);
    }*/
      
    Serial.print("   ANGLE:");
    Serial.print(degAngle);

    Serial.print("\n");

    //delay(1000);
}
