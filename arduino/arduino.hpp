#pragma once

#include <windows.h>
#include <iostream>
#include <string>
#include <conio.h> // _kbhit(), _getch() を使うために追加
#include <vector>
#include <sstream>
#include <iomanip>


// シリアル通信の状態を保持する構造体
struct SerialContext {
    HANDLE hSerial = INVALID_HANDLE_VALUE;
    std::string lineBuffer;
};

class arduino
{
private:
    /* data */
    inline static bool task_complete;
    inline static double last_sent_target;
    inline static std::vector<double> returned_values;
public:
    arduino() = default;
    ~arduino() {
        // 終了時にシリアルポートが開いていれば閉じる
        if (ctx.hSerial != NULL && ctx.hSerial != INVALID_HANDLE_VALUE) {
            CloseHandle(ctx.hSerial);
            ctx.hSerial = INVALID_HANDLE_VALUE;
        }
    }


    inline static SerialContext ctx;

    static bool init();
    
    static void set_task_complete(bool finished);

    static bool get_task_complete();

    static void pulse_output(double move_range);

    static double get_current_position();

    static bool read_serial();

    static void free_pin_high();
    static void init_pin_high();
    static void close();
};
