#include "arduino.hpp"

const char* portName = "\\\\.\\COM17";

double arduino::get_current_position() {
    if (returned_values.size() >= 1) {
        return returned_values[0];
    }
    return 0.0;
}

void arduino::set_task_complete(bool finished) {
    task_complete = finished;
}

bool arduino::get_task_complete() {
    if (returned_values.size() >= 3) {
        bool arduino_done = (returned_values[1] != 0);
        double echoed_target = returned_values[2];

        if (arduino_done && std::abs(echoed_target - last_sent_target) < 0.01) {
            task_complete = true;
        } else {
            task_complete = false;
        }
    }
    return task_complete;
}

std::vector<double> parseDoubles(const std::string& str) {
    std::vector<double> result;
    std::stringstream ss(str);
    std::string item;

    while (std::getline(ss, item, ',')) {
        try {
            result.push_back(std::stod(item));
        } catch (...) {
            // 変換できない要素があればスキップ
        }
    }
    return result;
}

std::string vectorToString(const std::vector<double>& vec, int precision = 4) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision);

    for (size_t i = 0; i < vec.size(); ++i) {
        if (i > 0) {
            oss << ",";
        }
        oss << vec[i];
    }
    return oss.str();
}

bool sendToArduino(std::vector<double> send_data) {
    std::string data = vectorToString(send_data);
    std::string message = data + "\n";
    DWORD bytesWritten = 0;

    if (!WriteFile(arduino::ctx.hSerial, message.c_str(), static_cast<DWORD>(message.size()), &bytesWritten, NULL)) {
        std::cerr << "送信エラーが発生しました。" << std::endl;
        return false;
    }
    return bytesWritten == message.size();
}

bool arduino::init() {
    ctx.hSerial = CreateFileA(
        portName,
        GENERIC_READ | GENERIC_WRITE,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if (ctx.hSerial == INVALID_HANDLE_VALUE) {
        std::cerr << "ポートを開けませんでした。COM番号やArduinoIDEのシリアルモニタが閉じているか確認してください。" << std::endl;
        return false;
    }

    DCB dcbSerialParams = { 0 };
    dcbSerialParams.DCBlength = sizeof(dcbSerialParams);
    if (!GetCommState(ctx.hSerial, &dcbSerialParams)) {
        std::cerr << "通信状態の取得に失敗しました。" << std::endl;
        CloseHandle(ctx.hSerial);
        return false;
    }

    dcbSerialParams.BaudRate = CBR_115200;
    dcbSerialParams.ByteSize = 8;
    dcbSerialParams.StopBits = ONESTOPBIT;
    dcbSerialParams.Parity   = NOPARITY;
    dcbSerialParams.fDtrControl = DTR_CONTROL_ENABLE;

    if (!SetCommState(ctx.hSerial, &dcbSerialParams)) {
        std::cerr << "通信設定の適用に失敗しました。" << std::endl;
        CloseHandle(ctx.hSerial);
        return false;
    }

    COMMTIMEOUTS timeouts = { 0 };
    timeouts.ReadIntervalTimeout         = MAXDWORD;
    timeouts.ReadTotalTimeoutConstant    = 0;
    timeouts.ReadTotalTimeoutMultiplier = 0;
    SetCommTimeouts(ctx.hSerial, &timeouts);

    PurgeComm(ctx.hSerial, PURGE_RXCLEAR | PURGE_TXCLEAR);
    Sleep(2000); // Arduinoの自動リセット完了待ち

    std::cout << "受信準備完了" << std::endl;
    return true;
}

bool arduino::read_serial() {
    char ch;
    DWORD bytesRead;
    bool updated = false;

    // バッファに溜まっているデータを一気に読み切る（whileに変更）
    while (ReadFile(ctx.hSerial, &ch, 1, &bytesRead, NULL) && bytesRead > 0) {
        if (ch == '\n') {
            if (!ctx.lineBuffer.empty() && ctx.lineBuffer.back() == '\r') {
                ctx.lineBuffer.pop_back();
            }

            std::vector<double> values = parseDoubles(ctx.lineBuffer);
            
            // 2つ以上（current_pos と task_complete）正しくパースできた時だけ更新する
            if (values.size() >= 3) {
                returned_values = values;
                updated = true;
            }

            ctx.lineBuffer.clear();
        } else {
            ctx.lineBuffer += ch;
        }
    }
    return updated;
}

void arduino::pulse_output(double move_range) {
    // 移動指令を送った直後は、Arduinoからの返答を待つ前に未完了(false)にしておくと安全
    task_complete = false;
    last_sent_target = move_range;
    if (returned_values.size() >= 2) {
        returned_values[1] = 0.0;
    }
    sendToArduino({move_range, 0.0, 0.0});
}

void arduino::free_pin_high() {
    sendToArduino({0.0, 0.0, 1.0});
}

void arduino::init_pin_high() {
    last_sent_target = 0.0;
    task_complete = false;
    sendToArduino({0.0, 1.0, 0.0});
}

void arduino::close() {
    if (ctx.hSerial != INVALID_HANDLE_VALUE) {
        // 終了前に安全のためバッファをクリアする
        PurgeComm(ctx.hSerial, PURGE_RXCLEAR | PURGE_TXCLEAR);
        CloseHandle(ctx.hSerial);
        ctx.hSerial = INVALID_HANDLE_VALUE;
        std::cout << "シリアルポートを閉じました。" << std::endl;
    }
    task_complete = true;
}