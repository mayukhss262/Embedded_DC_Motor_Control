# How to Use the Library

This is a modular motor control library, created exclusively for the Blue Pill STM32F103 to control DC Motors along with a magnetic encoder. Currently, this library supports only the AS5600 magnetic encoder. The earlier version could handle only a single encoder but now we can handle multiple ones using an I2C Multiplexer. Any motor driver board that works similar to the Cytron MD10A can be used, along with the ACS712 current sensor

There are four header files included, "driver.h", "MultiAS5600.h", "ACS712.h" and "MultiMotorcontrol.h". The latter depends on the former three.

## Connections

* Driver PWM pin to Microcontroller PWM pin
* Driver DIR pin to Microcontroller Digital Output Pin (5V tolerant)
* SDA and SCL of Encoder to SDi and SCi of Multiplexer
* SDA and SCL of Multiplexer to SDA and SCL of Microcontroller
* Motor to Driver outputs and the ACS712 in series
* VCC and GND of ACS712 to the respective lines
* OUT of ACS712 to Analog Input pin 

## Instructions

In order to use this header for motor control, first make sure you have the proper connections, as explained above. Then, just `#include "Multimotorcontrol.h"` and initialise a **motorController** object as

`motorController objectname(pwmPin, dirPin, csPin encChannel`

`csPin` is the ADC pin used for current sensing\
`dirPin` is the pin connected to DIR pin of driver\
`pwmPin` is the pin connected to PWM pin of the driver. Make sure it can generate a PWM signal and is 5V tolerant\
`encChannel` is the multiplexer channel that was used for the encoder

This object has the following public member functions:

* `void init()` initialises the **motorController** object

* `void LoopCurrentControl(float max_curr, char dir)` executes one loop of current control. The motor will never draw a current more than **max_curr** while rotating in the direction specified via **dir** (either 'a' or 'c'). Keep calling this function at a particular frequency (must be lesser than 1kHz) for current control.

* `void LoopPositionControl(float target_angle, int max_duty_cycle)` executes a single loop of position control. The second argument helps adjust the maximum speed at which the motor will move throughout the entire course of its action, on a scale from 0-65535. The inputs can be signed. Keep calling this function at a particular frequency (must be lesser than 1kHz) for position control.

* `void LoopImpedanceControl(float target_angle, float K, float damp, int max_duty_cycle)` executes a single loop of Impedance control. The last argument helps adjust the maximum speed at which the motor will move throughout the entire course of its action, on a scale from 0-65535. The inputs can be signed. The second and the third argument controls the stiffness and the damping. Keep calling this function at a particular frequency (must be lesser than 1kHz) for position control.

## Examples

Position Control

    #include "MultiMotorControl.h"
    #include<Wire.h>

    motorController c1(PA8, PB12, PA0, 1);
    HardwareTimer timer_2(2);

    void setup(){
        Wire.begin();

        c1.init();

        timer_2.pause();
        timer_2.setPeriod(1000);
        timer_2.setMode(2, TIMER_OUTPUT_COMPARE);
        timer_2.setCompare(2,1);
        timer_2.attachInterrupt(2,handler);
        timer_2.refresh();
        timer_2.resume();
    }

    void loop(){
    }

    void handler()
    {
        c1.LoopPositionControl(5400,30000);
    }

Current Control

    #include "MultiMotorControl.h"
    #include<Wire.h>

    motorController c1(PA8, PB12, PA0, 1);
    HardwareTimer timer_2(2);

    void setup(){
        Wire.begin();

        c1.init();

        timer_2.pause();
        timer_2.setPeriod(1000);
        timer_2.setMode(2, TIMER_OUTPUT_COMPARE);
        timer_2.setCompare(2,1);
        timer_2.attachInterrupt(2,handler);
        timer_2.refresh();
        timer_2.resume();
    }

    void loop(){
    }

    void handler()
    {
        c1.LoopCurrentControl(4.7,'c');
    }

Impedance Control

    #include "MultiMotorControl.h"
    #include<Wire.h>

    motorController c1(PA8, PB12, PA0, 1);
    HardwareTimer timer_2(2);

    void setup(){
        Wire.begin();

        c1.init();

        timer_2.pause();
        timer_2.setPeriod(1000);
        timer_2.setMode(2, TIMER_OUTPUT_COMPARE);
        timer_2.setCompare(2,1);
        timer_2.attachInterrupt(2,handler);
        timer_2.refresh();
        timer_2.resume();
    }

    void loop(){
    }

    void handler()
    {
        c1.LoopImpedanceControl(5400, 0.01, 0.001, 40000);
    }

Controlling two motors

    #include "MultiMotorControl.h"
    #include<Wire.h>

    motorController c1(PA8, PB12, PA0, 1);
    motorController c2(PB8, PB15, PA1, 0);
    HardwareTimer timer_3(3);

    void setup(){
        Wire.begin();

        c1.init();

        timer_3.pause();
        timer_3.setPeriod(500);
        timer_3.setMode(1, TIMER_OUTPUT_COMPARE);
        timer_3.setCompare(1,1);
        timer_3.attachInterrupt(1,handler);
        timer_3.refresh();
        timer_3.resume();
    }

    void loop(){
    }

    void handler()
    {
        c1.seek_position(5400,30000);
        c2.seek_current(3.1, 'c');
    }

## TO-DO

* Find correlation between current and torque
