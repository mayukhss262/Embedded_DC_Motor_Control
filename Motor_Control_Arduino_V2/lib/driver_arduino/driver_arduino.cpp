#include "driver_arduino.h"
#include "Arduino.h"

driver::driver(int p1, int p2){
    pwmPin = p1;
    dirPin = p2;
}

void driver::init(){

    pinMode(pwmPin, OUTPUT);
    pinMode(dirPin, INPUT);

    digitalWrite(dirPin, HIGH);
    dir = 'a';
    digitalWrite(pwmPin, LOW);
}

void driver::drive(int duty){
    analogWrite(pwmPin, duty);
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
