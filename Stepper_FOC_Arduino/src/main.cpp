#include <Arduino.h>

#include <SimpleFOC.h>

#define pwm_a1 3
#define pwm_a2 5
#define pwm_b1 6
#define pwm_b2 9
#define en_a 2
#define en_b 8

MagneticSensorI2C sensor = MagneticSensorI2C(AS5600_I2C);

StepperDriver4PWM driver = StepperDriver4PWM(pwm_a1, pwm_a2, pwm_b1, pwm_b2, en_a, en_b);

StepperMotor motor = StepperMotor(50);

void setup()
{ 
  Serial.begin(115200);
  
  sensor.init();
  Serial.println(1);
  motor.linkSensor(&sensor);
  Serial.println(2);

  //driver.pwm_frequency=490;
  driver.voltage_power_supply=12;
  driver.voltage_limit=12;
  driver.init();
  Serial.println(3);
  
  motor.linkDriver(&driver);
  Serial.println(4);
  motor.controller = MotionControlType::angle;
  
  motor.PID_velocity.P = 0.02;
  motor.PID_velocity.I = 0;
  motor.PID_velocity.D = 0.001;

  motor.LPF_velocity.Tf = 0.01;
  motor.P_angle.P = 20;
  motor.velocity_limit = 50;
  motor.voltage_limit = 12;

  motor.init();
  Serial.println(5);

  motor.initFOC(2.15, Direction::CW);
  
  Serial.println(6);
}

void loop()
{
  motor.loopFOC();
  Serial.println(7);
  motor.move(2.15);
}