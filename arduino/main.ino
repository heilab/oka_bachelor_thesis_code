const int INIT_PIN = 2;
const int FREE_PIN = 3;
const int PULSE_PIN_PLUS_HIGH = 4;
const int PULSE_PIN_MINUS_HIGH = 5;
const int PULSE_PIN_PLUS_LOW = 6;
const int PULSE_PIN_MINUS_LOW = 7;

const int INIT_PIN = 12;
const int FREE_PIN = 13;
const int PULSE_PIN_CW_HIGH = 8;
const int PULSE_PIN_CW_LOW = 9;
const int PULSE_PIN_CCW_HIGH = 10;
const int PULSE_PIN_CCW_LOW = 11;

long current_pos = 0;
long target_pos = 0;
long max_pos = 255;
long one_step = 1;

bool task_complete = true; // 初期状態は停止中なのでtrue

// 周期管理用
unsigned long prev_pulse_micros = 0;
const unsigned long PULSE_INTERVAL_US = 1000; // パルス周期（1000us = 1ms = 1kHz）

unsigned long prev_serial_millis = 0;
const unsigned long SERIAL_INTERVAL_MS = 100; // 現在位置と完了フラグの送信周期（100msごと）

// シリアル受信バッファ（処理を止めないため）
char rx_buffer[64];
uint8_t rx_index = 0;

void setup() {
  Serial.begin(115200);
  pinMode(INIT_PIN, OUTPUT);
  pinMode(FREE_PIN, OUTPUT);
  pinMode(PULSE_PIN_PLUS_HIGH, OUTPUT);
  pinMode(PULSE_PIN_MINUS_HIGH, OUTPUT);
  pinMode(PULSE_PIN_PLUS_LOW, OUTPUT);
  pinMode(PULSE_PIN_MINUS_LOW, OUTPUT);

  // 初期状態をすべてLOWに設定
  digitalWrite(INIT_PIN, LOW);
  digitalWrite(FREE_PIN, LOW);
  digitalWrite(PULSE_PIN_PLUS_HIGH, HIGH);
  digitalWrite(PULSE_PIN_PLUS_LOW, LOW);
  digitalWrite(PULSE_PIN_MINUS_HIGH, HIGH);
  digitalWrite(PULSE_PIN_MINUS_LOW, LOW);
}

void loop() {
  unsigned long now_micros = micros();
  unsigned long now_millis = millis();

  // ---------------------------------------------------------
  // 1. シリアル受信（1文字ずつ読み取り、周期を乱さない）
  // ---------------------------------------------------------
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (rx_index > 0) {
        rx_buffer[rx_index] = '\0';
        parseCommand(rx_buffer);
        rx_index = 0;
      }
    } else if (rx_index < sizeof(rx_buffer) - 1) {
      rx_buffer[rx_index++] = c;
    }
  }

  // ---------------------------------------------------------
  // 2. 一定周期でのパルス出力（delayを使わずmicrosで管理）
  // ---------------------------------------------------------
  if (now_micros - prev_pulse_micros >= PULSE_INTERVAL_US) {
    prev_pulse_micros = now_micros;

    if (current_pos < target_pos) {
      // プラス方向へ1パルス出力（初期状態がLOWなのでHIGHにしてからLOWに戻す）
      digitalWrite(PULSE_PIN_PLUS_HIGH, HIGH);
      digitalWrite(PULSE_PIN_PLUS_LOW, LOW);
      delayMicroseconds(5); // ドライバ認識用のパルス幅
      digitalWrite(PULSE_PIN_PLUS_HIGH, LOW);
      digitalWrite(PULSE_PIN_PLUS_LOW, LOW);

      current_pos += one_step;
      task_complete = false;
    } 
    else if (current_pos > target_pos) {
      // マイナス方向へ1パルス出力
      digitalWrite(PULSE_PIN_MINUS_HIGH, HIGH);
      digitalWrite(PULSE_PIN_MINUS_LOW, LOW);
      delayMicroseconds(5); // ドライバ認識用のパルス幅
      digitalWrite(PULSE_PIN_MINUS_HIGH, LOW);
      digitalWrite(PULSE_PIN_MINUS_LOW, LOW);

      current_pos -= one_step;
      task_complete = false;
    } 
    else {
      // 目標位置に到達済み
      task_complete = true;
    }
  }

  // ---------------------------------------------------------
  // 3. 一定周期でのステータス送信（100msごと）
  // ---------------------------------------------------------
  if (now_millis - prev_serial_millis >= SERIAL_INTERVAL_MS) {
    prev_serial_millis = now_millis;
    
    // "現在位置,完了フラグ" の形式で送信（例: "120,0" または "255,1"）
    Serial.print(current_pos);
    Serial.print(",");
    Serial.println(task_complete ? 1 : 0);
  }
}

// カンマ区切りの3つの数値（小数対応）を解析する関数
void parseCommand(char* cmd) {
  char* token1 = strtok(cmd, ",");
  char* token2 = strtok(NULL, ",");
  char* token3 = strtok(NULL, ",");

  if (token1 != NULL && token2 != NULL && token3 != NULL) {
    float move_range = atof(token1);
    int init_pin_val = atoi(token2);
    int free_pin_val = atoi(token3);

    if (init_pin_val == 1) {
      digitalWrite(INIT_PIN, HIGH);
      delay(100);
      digitalWrite(INIT_PIN, LOW);
      current_pos = 0;
      target_pos = 0;
      task_complete = true;
    } 
    else if (free_pin_val == 1) {
      digitalWrite(FREE_PIN, HIGH);
      delay(100);
      digitalWrite(FREE_PIN, LOW);
      target_pos = current_pos;
      task_complete = true;
    } 
    else {
      target_pos = current_pos + (long)round(move_range);
      if (target_pos > max_pos) {
        target_pos = max_pos;
      } else if (target_pos < 0) {
        target_pos = 0;
      }
      // 新しい目標が設定された時点で未完了にする
      if (current_pos != target_pos) {
        task_complete = false;
      }
    }
  }
}