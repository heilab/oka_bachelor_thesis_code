#pragma once

#include <iostream>
#include <conio.h>
#include "timer/timer.hpp"
#include "status/status.hpp"
#include "arduino/arduino.hpp"
#include "drive/drive.hpp"
#include "sensor/sensor.hpp"
#include "params/params.hpp"

class task
{
private:
    inline static bool start_task = false;
    inline static bool hanging_done = false; // ぶら下がり完了判定用フラグ
    inline static bool finished_logged = false; // 終了ログの連打防止用

    inline static timer task_timer;

public:
    task() = default;
    ~task() = default;

    static void init();
    static void update();

    static void inserting();
    static void hanging();
    static void load_release();
    static void prepare_for_manumal_change();
    static void exserting();
};