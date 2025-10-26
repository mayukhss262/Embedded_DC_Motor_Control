#include "driver.h"
#include "Arduino.h"

driver::driver(int p1, int p2){
    pwmPin = p1;
    dirPin = p2;
}

void driver::init(){

    pinMode(pwmPin, OUTPUT);
    pinMode(dirPin, OUTPUT);

    digitalWrite(dirPin, HIGH);
    dir = 'a';
    analogWrite(pwmPin, 0);
    Serial.println("driver");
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
