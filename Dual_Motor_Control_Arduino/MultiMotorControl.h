#include "driver.h"
#include "MultiAS5600.h"
#include "ACS712.h"

#ifndef motorcontrol_h
#define motorcontrol_h

class motorController{

    public:
        driver d;
        encoder e;
        currentSensor cs;
        
        float Vcc;
        float maxCurr;
        float maxAngle;
        
        float position_0;
        float position_1;

        float current_0;
        float current_1;

        float filtered_pos_1;
        float filtered_pos_0;

        float filtered_curr_1;
        float filtered_curr_0;

        float Kp_pos;
        float Kd_pos;

        float Kp_curr;
        float Ki_curr;       

        motorController(int p1, int p2, int p3, int num);
        
        void filter_position();
        void filter_current();
        void refresh();

        void init();

        void updateState();
        void LoopPositionControl(float pos_ref, int max_duty_cycle);
        void LoopCurrentControl(float curr_ref, char curr_dir);
        void LoopImpedanceControl(float pos_ref, float K, float damp, int max_duty_cycle);

};

#endif
