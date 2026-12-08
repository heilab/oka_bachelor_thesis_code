#pragma once
#include <chrono>

class timer
{
private:
    /* data */ 
    double start_time = 0.0;
public:
    timer();
    ~timer() = default;

    void reset();

    double elapsed() const;
};