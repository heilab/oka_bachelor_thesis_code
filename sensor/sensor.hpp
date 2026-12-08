#pragma once

#include <windows.h>
#include <cstdio>
#include <vector>

// DLL関数ポインタの型定義
typedef void (CALLBACK *FUNC_Initialize)();
typedef void (CALLBACK *FUNC_Finalize)();
typedef bool (CALLBACK *FUNC_PortOpen)(int);
typedef bool (CALLBACK *FUNC_PortClose)(int);
typedef bool (CALLBACK *FUNC_SetSerialMode)(int, bool);
typedef bool (CALLBACK *FUNC_GetSerialData)(int, double*, char*);
typedef bool (CALLBACK *FUNC_GetLatestData)(int, double*, char*);
typedef bool (CALLBACK *FUNC_GetSensorLimit)(int, double*);
typedef bool (CALLBACK *FUNC_GetSensorInfo)(int, char*);

class sensor
{
private:
    inline static HMODULE hDll = NULL;
    inline static int portNo = 16;
    inline static char SerialNo[9] = {0};
    inline static char Status = 0;
    inline static double Limit[6] = {0};
    inline static double Data[6] = {0};
    inline static double Fx = 0, Fy = 0, Fz = 0, Mx = 0, My = 0, Mz = 0;
    inline static double Fx_base = 0, Fy_base = 0, Fz_base = 0, Mx_base = 0, My_base = 0, Mz_base = 0;
    inline static bool is_connected = false;

    // DLL関数ポインタ（クラス内で共有するため inline static にする）
    inline static FUNC_Initialize Initialize = nullptr;
    inline static FUNC_Finalize Finalize = nullptr;
    inline static FUNC_PortOpen PortOpen = nullptr;
    inline static FUNC_PortClose PortClose = nullptr;
    inline static FUNC_SetSerialMode SetSerialMode = nullptr;
    inline static FUNC_GetSerialData GetSerialData = nullptr;
    inline static FUNC_GetLatestData GetLatestData = nullptr;
    inline static FUNC_GetSensorLimit GetSensorLimit = nullptr;
    inline static FUNC_GetSensorInfo GetSensorInfo = nullptr;

public:
    sensor() = default;
    ~sensor() = default;

    static bool init();
    static void read_sensor();
    static std::vector<double> get_all_values();
    static double get_fz_value();
    static void finalize();
};