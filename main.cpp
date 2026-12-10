#include <windows.h>
#include "action/action.hpp"
#include <iostream>

int main(){
    SetConsoleOutputCP(CP_UTF8);
    std::cout << "初期化処理" << std::endl;
    action::init();
    std::cout << "エンターキーで実験開始" << std::endl;
    action::loop();
}