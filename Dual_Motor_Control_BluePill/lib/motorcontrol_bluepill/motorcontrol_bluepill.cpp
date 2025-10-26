#include "motorcontrol_bluepill.h"
#include "Arduino.h"

motorController::motorController(int p1, int p2, int num):d(p1, p2), e(num){

    Vcc = 12;
    maxRPM = 4500;
    maxAngle = 110000;

    Kp_pos = 2000;
    Ki_pos = 0;
    Kd_pos = 0.00555;

    position_0 = 0;
    position_1 = 0;
    
    filtered_pos_1 = 0;
    filtered_pos_0 = 0;
}

void motorController::filter_position(){
    filtered_pos_1 = filtered_pos_0;
    filtered_pos_0 = 0.969*filtered_pos_1 + 0.0155*position_0 + 0.0155*position_1;
    //Serial.println(filtered_pos_0);
    //Serial.print(" ");
}

void motorController::refresh(){

    position_0 = e.getAngle();
    position_1 = position_0;

    filtered_pos_1 = position_0;
    filtered_pos_0 = filtered_pos_1;

    //curr_time = micros()/1e6;
    //prev_time = curr_time;
}

void motorController::init(){
    //refresh();
    d.init();
    e.init();
    refresh();
}

void motorController::updateState(){

    position_1 = position_0;

    position_0 = e.getAngle();

    filter_position();

    //prev_time = curr_time;
    //curr_time = micros()/1e6;
}

void motorController::seek_position(float pos_ref, int max_duty_cycle){

    updateState();

    if(pos_ref - position_0>0){
        d.setDir('a');
    }
    else{
        d.setDir('c');
    }
    
    float error_P = 0;
    float controlKp_P = 0;
    float controlKd_P = 0;
    int duty_cycle = 0;


    error_P = (pos_ref - filtered_pos_0)/maxAngle;

    controlKp_P = Kp_pos*(error_P);
    // controlKi_P += Ki_pos*(error_P)*(curr_time-prev_time);
    controlKd_P = Kd_pos*(filtered_pos_1-filtered_pos_0)*100;

    duty_cycle = 65535*(controlKp_P + controlKd_P)/Vcc;
    //Serial.println(duty_cycle);
    //Serial.println(duty_cycle);

    if(duty_cycle<0){
        d.setDir('c');
        duty_cycle *= -1;
    }
    else{
        d.setDir('a');
    }

    if(duty_cycle>max_duty_cycle){
        d.drive(max_duty_cycle);
    }
    else if(duty_cycle<0){
        d.drive(0);
    }
    else{
        d.drive(duty_cycle);
    }


}
