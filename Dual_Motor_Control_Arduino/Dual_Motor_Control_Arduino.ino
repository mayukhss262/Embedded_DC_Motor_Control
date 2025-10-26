#include "MultiMotorControl.h"
#include<Wire.h>

motorController c1(9, 8, A0, 7);
//motorController c2(6,7,A1,3);

volatile float pot;
float angle1;
float angle2;

void setup()
{
  Serial.begin(115200);
  Wire.begin();
  //Serial.println("begin");
  c1.init();
  //c2.init();
  Serial.println("init");
  delay(2000);
}

void loop()
{
  //Serial.println("loop");
  /*
  long time = (int)(millis()/1000);
  //angle1 = (analogRead(A3)/1023.0)*1200;
  //angle2 = ((analogRead(A2)/1023.0)*800) - 300;

  if(time%10 < 3){
    angle1 = 40*17;
    angle2 = 40*17;
  }

  else if(time%10<5){
    angle1 = 40*17;
    angle2 = 75*17;
  }

  else if(time%10<8){
    angle1 = 40*17;
    angle2 = 20*17;
  }

  else{
    angle1 = 0;
    angle2 = 0;
  }
  // Serial.print(time);
  // Serial.print("  ");
  // Serial.print(angle1);
  // Serial.print("  ");
  // Serial.println(angle2);
  */
  /*
  c1.LoopImpedanceControl(500, 0.012,0.0004, 200);
  c2.LoopImpedanceControl(500, 0.006,0.0002, 200);
  */
  c1.LoopPositionControl(1600, 200);
  //c2.LoopPositionControl(1600, 200);
  Serial.println();

}
