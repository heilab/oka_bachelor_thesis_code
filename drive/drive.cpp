#include <iostream>

#include "drive.hpp"
#include "arduino/arduino.hpp"
#include "params/params.hpp"
#include "status/status.hpp"

drive::drive()
{
}

drive::~drive()
{
}

void drive::motor_free(){
    arduino::free_pin_high();
}

void drive::motor_drive(double move_range){
    arduino::pulse_output(move_range);
    arduino::set_task_complete(false);
}

void drive::init_pos(){
    arduino::init_pin_high();
    arduino::set_task_complete(false);
}