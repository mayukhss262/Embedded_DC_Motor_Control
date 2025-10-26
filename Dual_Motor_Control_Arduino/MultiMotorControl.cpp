#include "MultiMotorControl.h"
#include "Arduino.h"

motorController::motorController(int p1, int p2, int p3, int num):d(p1, p2), cs(p3), e(num){

    Vcc = 12.0;
    maxCurr = 10;
    maxAngle = 3000;

    /*PD control constants for position control*/
    Kp_pos = 800;
    Kd_pos = 0.0042;

    /*PI control constants for current control*/
    Kp_curr = 1500;
    Ki_curr = 20;

    /*
      position_0 : Stores unfiltered reading from encoder of the current timestep
      position_1 : Stores unfiltered reading from encoder of the previous timestep
      filtered_pos_0: Stores filtered reading from encoder of the current timestep
      filtered_pos_1: Stores filtered reading from encoder of the previous timestep
    */
    position_0 = 0;
    position_1 = 0;
    filtered_pos_1 = 0;
    filtered_pos_0 = 0;

    /*
      current_0 : Stores unfiltered reading from current sensor of the current timestep
      current_1 : Stores unfiltered reading from current sensor of the previous timestep
      filtered_curr_0: Stores filtered reading from current sensor of the current timestep
      filtered_curr_1: Stores filtered reading from current sensor of the previous timestep
    */

    current_0 = 0;
    current_1 = 0;
    filtered_curr_0 = 0;
    filtered_curr_1 = 0;
}

void motorController::filter_position(){
  /*Digital Low Pass Filter*/
    filtered_pos_1 = filtered_pos_0;
    filtered_pos_0 = 0.969*filtered_pos_1 + 0.0155*position_0 + 0.0155*position_1;

   Serial.print(filtered_pos_0);
  Serial.print(" ");
}

void motorController::filter_current(){
    /*Digital Low Pass Filter*/
    filtered_curr_1 = filtered_curr_0;
    filtered_curr_0 = 0.969*filtered_curr_1 + 0.0155*current_0 + 0.0155*current_1;

   // Serial.print(filtered_curr_0);
    //Serial.print("  ");
}

void motorController::refresh(){

    position_0 = e.getAngle();
    position_1 = position_0;

    filtered_pos_1 = position_0;
    filtered_pos_0 = filtered_pos_1;

    current_0 = cs.getCurr();
    current_1 = current_0;

    filtered_curr_1 = current_0;
    filtered_curr_0 = filtered_curr_1;
}

void motorController::init(){

    d.init();
    e.init();
    cs.init();
    cs.calibrate();
    refresh();
}

void motorController::updateState(){

    /*Take readings from sensor and filter*/

    position_1 = position_0;
    current_1 = current_0;

    position_0 = e.getAngle();
    current_0 = cs.getCurr();

    filter_position();
    filter_current();
}

void motorController::LoopPositionControl(float pos_ref, int max_duty_cycle){

    /*Get current State*/
    updateState();

    /*Evaluate direction of rotation*/
    if(pos_ref - position_0>0){
        d.setDir('a');
    }
    else{
        d.setDir('c');
    }
    
    /*Evaluate error and control input*/
    float error_P = 0;
    float controlKp_P = 0;
    float controlKd_P = 0;
    int duty_cycle = 0;


    error_P = (pos_ref - filtered_pos_0)/maxAngle;
    controlKp_P = Kp_pos*(error_P);
    controlKd_P = Kd_pos*(filtered_pos_1-filtered_pos_0)*1000;
    /*CAUTION: Change the above line according to the frequency of execution of the control loop for proper results*/

    duty_cycle = 255*(controlKp_P + controlKd_P)/Vcc;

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

void motorController::LoopCurrentControl(float curr_ref, char curr_dir)
{ 
  /*Get current state and set direction*/
  updateState();
  d.setDir(curr_dir);
  
  /*Evaluate control input*/
  float error_curr = 0;
  float controlKp_curr = 0;
  float controlKi_curr = 0;
  int duty_cycle = 0;

  error_curr = (curr_ref - filtered_curr_0)/maxCurr;

  controlKp_curr = Kp_curr*(error_curr);
  controlKi_curr += Ki_curr*(error_curr)*0.001;
  /*CAUTION: Change the above line according to the frequency of execution of the control loop for proper results*/


  if(controlKi_curr > Vcc)
  {
    controlKi_curr = 0;
  }

  duty_cycle = 255*(controlKp_curr + controlKi_curr)/Vcc;
  
  if(duty_cycle<0)
  {
    duty_cycle = 0;
  }
  else if(duty_cycle>250)
  {
    duty_cycle = 250;
  }

  d.drive(duty_cycle);
  
}

void motorController::LoopImpedanceControl(float pos_ref, float K, float damp, int max_duty_cycle){

  float error_curr = 0;
  float controlKp_curr = 0;
  float controlKi_curr = 0;
  float duty_cycle = 0;
  
  /*Get current state*/
  updateState();

  /*Find target current*/
  float target_curr = K*(pos_ref - filtered_pos_0) - damp*(filtered_pos_0 - filtered_pos_1)*1000;

  /*Set Direction*/
  if(target_curr > 0){
    d.setDir('a');
  }
  else{
    d.setDir('c');
    target_curr *= -1;
  }

  /*Evaluate error and apply control*/
  error_curr = (target_curr - filtered_curr_0)/maxCurr;

  controlKp_curr = Kp_curr*(error_curr);
  controlKi_curr += Ki_curr*(error_curr)*0.001;

  if(controlKi_curr > Vcc)
  {
    controlKi_curr = 0;
  }

  duty_cycle = 255*(controlKp_curr + controlKi_curr)/Vcc;
  //Serial.println(duty_cycle);

  if(duty_cycle<0)
  {
    duty_cycle = 0;
  }
  else if(duty_cycle>max_duty_cycle)
  {
    duty_cycle = max_duty_cycle;
  }
  
  d.drive(duty_cycle);
}
