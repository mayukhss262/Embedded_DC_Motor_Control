#include "driver_bluepill.h"
#include "Arduino.h"

driver::driver(int p1, int p2){
    pwmPin = p1;
    dirPin = p2;
}

void driver::init(){

    pinMode(pwmPin, PWM);
    pinMode(dirPin, OUTPUT);

    digitalWrite(dirPin, HIGH);
    dir = 'a';
    pwmWrite(pwmPin, 0);
}

void driver::drive(int duty){
    pwmWrite(pwmPin, duty);
}

void driver::setDir(char d){
    if(d == 'c'){
        digitalWrite(dirPin, HIGH);
        dir = 'a';
    }

    else if(d == 'a'){
        digitalWrite(dirPin, LOW);
        dir = 'c';
    }
}
