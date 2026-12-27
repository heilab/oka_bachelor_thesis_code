#include <chrono>
#include <thread>

#include "action.hpp"
#include "status/status.hpp"
#include "task/task.hpp"
#include "status/status.hpp"
#include "arduino/arduino.hpp"
#include "sensor/sensor.hpp"
#include "logger/MechLog.hpp"
#include "cam/camera.hpp"


action::action(/* args */)
{
}

action::~action()
{
}

const auto control_period = std::chrono::milliseconds(100);

auto next_time = std::chrono::steady_clock::now();

bool action::init()
{
    if(!MechLog::init()) {
        return false;
    };
    if(!sensor::init()) {
        return false;
    };
    if(!arduino::init()) {
        return false;
    };
    mechanism.init();
    task::init();
    return true;
}

void action::loop()
{
    while(true)
    {   
        next_time += control_period;
        if (mechanism.current_state == status::FINISHED)
        {
            MechLog::close();
            arduino::close();
            break;
        }
        // 周期処理
        sensor::read_sensor();
        arduino::read_serial();
        mechanism.update_current_position();
        task::update();
        MechLog::update();

        if (cv::waitKey(1) == 27) {
            MechLog::close();
            arduino::close();
            break;
        }

        std::this_thread::sleep_until(next_time);
    }
}
