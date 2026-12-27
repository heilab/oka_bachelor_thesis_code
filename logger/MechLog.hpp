#pragma once
#include "sensor/sensor.hpp"
#include "status/status.hpp"
#include "cam/camera.hpp"
#include "timer/timer.hpp"
#include <iostream>
#include <iomanip>
#include <fstream>

class MechLog
{
private:
    inline static std::string exp_number = "0";
    inline static CamRec cam1;
    inline static CamRec cam2;
    inline static std::vector<double> force;

    inline static std::ofstream file;
    inline static timer log_timer;
    inline static bool is_open = false;
public:
    MechLog() = default;
    ~MechLog() = default;
    // camera.hpp の public に追加
    static bool get_ForceSensor_log();
    static bool init();
    static void update();
    static void close();
};