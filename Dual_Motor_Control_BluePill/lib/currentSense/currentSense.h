#ifndef currentSense_h
#define currentSense_h

#include "Arduino.h"

class currentSense{

    private:
        float curr;
        float floating;
        int cs_pin;
    
    public:
        currentSense(int pin);
        void init();
        float getCurr();
        void calibrate();
};

#endif
