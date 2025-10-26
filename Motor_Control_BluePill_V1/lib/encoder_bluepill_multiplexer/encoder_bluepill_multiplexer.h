#ifndef encoder_h
#define encoder_h

#include "Arduino.h"

class encoder{

    private:
        
        char magStatus;
        int rawLOW; 
        int rawHIGH; 
        int rawAngle;
        float degAngle; 
        float startAngle; 
        float correctedAngle; 
        float totalAngle;
        float totalAngle_prev;

        float t1;
        float t2;

        int quadrant; 
        int prev_quadrant; 
        int num_turns;

    public:
        encoder(int n);
        int num;
        void mux();
        void checkMagnet();
        void readAngle();
        void correctAngle();
        void checkQuadrantUpdateTurns();
        void init();
        float getAngle();
        float getVel();
};

#endif
