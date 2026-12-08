#include "timer.hpp"

timer::timer()
{
    reset();
}

void timer::reset()
{
    start_time = std::chrono::duration<double>(
        std::chrono::steady_clock::now().time_since_epoch()
    ).count();
}

double timer::elapsed() const
{
    double now = std::chrono::duration<double>(
        std::chrono::steady_clock::now().time_since_epoch()
    ).count();
    
    return now - start_time;
}