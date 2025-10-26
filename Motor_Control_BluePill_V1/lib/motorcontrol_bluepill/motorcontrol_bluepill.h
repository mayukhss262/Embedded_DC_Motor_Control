#include "driver_bluepill.h"
#include "encoder_bluepill_multiplexer.h"

#ifndef motorcontrol_h
#define motorcontrol_h

class motorController{

    public:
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

        motorController(int p1, int p2, int num);
        
        void filter_position();
        void refresh();

        void init();

        void updateState();
        void seek_position(float pos_ref, int max_duty_cycle);

};

#endif
