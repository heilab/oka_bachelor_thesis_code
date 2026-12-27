#include <windows.h>
#include "action/action.hpp"
#include <iostream>

int main(){
    while (true) {
        SetConsoleOutputCP(CP_UTF8);
        if(!action::init()) {
            std::cout << "初期化失敗" << std::endl;
            break;
        };
        std::cout << "実験開始" << std::endl;
        action::loop();
        std::cout << "実験終了" << std::endl;
    }
    return 0;
}