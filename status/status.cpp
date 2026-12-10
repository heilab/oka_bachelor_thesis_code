#include "status.hpp"
#include "arduino/arduino.hpp"

status::status(/* args */)
{
}

status::~status()
{
}

void status::init(){
    current_position = 0;
    current_state = READY;
}

void status::update_current_position(){
    current_position = arduino::get_current_position();
}

double status::get_current_position(){
    return current_position;
}