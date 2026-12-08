#pragma once

class drive
{
private:
    /* data */
public:
    drive(/* args */);
    ~drive();
    static void motor_free();

    static void motor_drive(double move_range);

    static void init_pos();
};