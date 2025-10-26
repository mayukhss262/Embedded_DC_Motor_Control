#include "driver_arduino.h"
#include "encoder_arduino.h"

#ifndef motorcontrol_h
#define motorcontrol_h

class motorController{

    private:
        driver d;
        encoder e;
        
        float Vcc;
        float maxRPM;
        float maxAngle;
        
        float position_0;
        float position_1;

        float filtered_pos_1;
        float filtered_pos_0;

        float Kp_pos;
        float Ki_pos;
        float Kd_pos;

        float prev_time;
        float curr_time;        

    public:

        motorController(int p1, int p2);
        
        void filter_position();
        void refresh();

        void init();

        void updateState();
        void seek_position(float pos_ref, int max_duty_cycle);

};

#endif
