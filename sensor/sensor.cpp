#include "sensor.hpp"

std::vector<double> sensor::get_all_values() {
    return {Fx-Fx_base, Fy-Fy_base, Fz-Fz_base, Mx-Mx_base, My-My_base, Mz-Mz_base};
}

double sensor::get_fz_value() {
    return abs(Fz-Fz_base);
}

bool sensor::init() {
    portNo = 16;

    // DLLのロード（実行ファイルと同じフォルダに CfsUsb.dll を置く必要があります）
    hDll = LoadLibraryA("CfsUsb.dll");
    if (hDll == NULL) {
        printf("CfsUsb.dllのロードに失敗しました。\n");
        return false;
    }

    // 関数アドレスの取得
    Initialize     = (FUNC_Initialize)GetProcAddress(hDll, "Initialize");
    Finalize       = (FUNC_Finalize)GetProcAddress(hDll, "Finalize");
    PortOpen       = (FUNC_PortOpen)GetProcAddress(hDll, "PortOpen");
    PortClose      = (FUNC_PortClose)GetProcAddress(hDll, "PortClose");
    SetSerialMode  = (FUNC_SetSerialMode)GetProcAddress(hDll, "SetSerialMode");
    GetSerialData  = (FUNC_GetSerialData)GetProcAddress(hDll, "GetSerialData");
    GetLatestData  = (FUNC_GetLatestData)GetProcAddress(hDll, "GetLatestData");
    GetSensorLimit = (FUNC_GetSensorLimit)GetProcAddress(hDll, "GetSensorLimit");
    GetSensorInfo  = (FUNC_GetSensorInfo)GetProcAddress(hDll, "GetSensorInfo");

    if (!Initialize || !PortOpen || !GetLatestData || !GetSensorLimit) {
        printf("DLL内の関数取得に失敗しました。\n");
        return false;
    }

    // DLLの初期化
    Initialize();

    // ポートオープン（最初に1回だけ開く）
    if (!PortOpen(portNo)) {
        printf("センサのポート(COM%d)を開けませんでした。\n", portNo);
        return false;
    }

    // センサ定格確認（最初に1回だけ取得）
    if (!GetSensorLimit(portNo, Limit)) {
        printf("センサ定格を確認できません。\n");
        PortClose(portNo);
        return false;
    } else {
        printf("力覚センサ　Fx定格:%.1f Fy定格:%.1f Fz定格:%.1f Mx定格:%.2f My定格:%.2f Mz定格:%.2f \n",Limit[0],Limit[1],Limit[2],Limit[3],Limit[4],Limit[5]);
    }

    if (GetSensorInfo(portNo, SerialNo)) {
        printf("センサ接続完了 SerialNo: %s\n", SerialNo);
    }

    is_connected = true;


    if (GetLatestData(portNo, Data, &Status)) {
        Fx_base = Limit[0] / 10000.0 * Data[0];
        Fy_base = Limit[1] / 10000.0 * Data[1];
        Fz_base = Limit[2] / 10000.0 * Data[2];
        Mx_base = Limit[3] / 10000.0 * Data[3];
        My_base = Limit[4] / 10000.0 * Data[4];
        Mz_base = Limit[5] / 10000.0 * Data[5];
    }

    return true;
}

void sensor::read_sensor() {
    if (!is_connected) return;

    // 最新データ1回分だけを高速に取得（ハンドシェイク読込）
    if (GetLatestData(portNo, Data, &Status)) {
        Fx = Limit[0] / 10000.0 * Data[0];
        Fy = Limit[1] / 10000.0 * Data[1];
        Fz = Limit[2] / 10000.0 * Data[2];
        Mx = Limit[3] / 10000.0 * Data[3];
        My = Limit[4] / 10000.0 * Data[4];
        Mz = Limit[5] / 10000.0 * Data[5];
    }
}

void sensor::finalize() {
    if (is_connected && PortClose) {
        PortClose(portNo);
        is_connected = false;
    }
    if (Finalize) {
        Finalize();
    }
    if (hDll) {
        FreeLibrary(hDll);
        hDll = NULL;
    }
}