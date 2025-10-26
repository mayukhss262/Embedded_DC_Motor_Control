#ifndef driver_h
#define driver_h

#include "Arduino.h"

class driver{

    private:
        int pwmPin;
        int dirPin;
        char dir;


    public:
        driver(int p1, int p2);
        void init();
        void setDir(char d);
        void drive(int duty);

};

#endif
