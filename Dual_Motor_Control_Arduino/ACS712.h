#ifndef ACS712_h
#define ACS712_h

#include "Arduino.h"

class currentSensor{

    private:
        float curr;
        float floating;
        int cs_pin;
    
    public:
        currentSensor(int pin);
        void init();
        float getCurr();
        void calibrate();
};

#endif
