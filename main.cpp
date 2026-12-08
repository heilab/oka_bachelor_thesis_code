#include <windows.h>
#include "action/action.hpp"

int main(){
    SetConsoleOutputCP(CP_UTF8);
    action::init();
    action::loop();
}