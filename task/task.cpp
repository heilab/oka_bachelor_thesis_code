#include "task.hpp"

double task_interval = 3.0; // s

void task::inserting() {
    // 移動中の過負荷監視のみ行う（駆動指令は状態遷移時に1回だけ送信済み）
    if (sensor::get_fz_value() > params::max_load) {
        drive::motor_free();
        mechanism.current_state = status::FINISHED;
        std::cout << "差込失敗（過負荷）" << std::endl;
    }
}

void task::hanging() {
    // 1ステップ完了するごとに次の1ステップを送る（シリアル溢れ防止）
    if (arduino::get_task_complete()) {
        drive::motor_drive(mechanism.get_current_position() - params::one_step);
    }

    if (arduino::get_current_position() < params::min_pos) {
        drive::motor_free();
        mechanism.current_state = status::FINISHED;
        std::cout << "ぶら下がり失敗（下限到達）" << std::endl;
    } else if (sensor::get_fz_value() >= params::weight_load) {
        // 目標荷重に達したら現在位置で停止指令を送り、完了フラグを立てる
        drive::motor_drive(0.0); 
        hanging_done = true;
    }
}

void task::load_release() {
    drive::motor_drive(params::manual_change_pos);
}

void task::prepare_for_manumal_change() {
    drive::motor_drive(params::manual_change_pos);
}

void task::exserting() {
    // 引抜中の過負荷監視のみ行う
    if (sensor::get_fz_value() < -params::max_load) {
        drive::motor_free();
        mechanism.current_state = status::FINISHED;
        std::cout << "引抜失敗（過負荷）" << std::endl;
    }
}

void task::init() {
    start_task = false;
    hanging_done = false;
    finished_logged = false;
    drive::init_pos();
}

void task::update() {
    if (_kbhit()) {
        int c = _getch();
        if (c == '\r' || c == '\n') {
            start_task = true;
        } else if (c == '0') {
            std::cout << "緊急停止" << std::endl;
            mechanism.current_state = status::FINISHED;
            start_task = false;
        }
    }

    switch (mechanism.current_state)
    {
    case status::READY:
        if (start_task) {
            start_task = false;
            // ★ 状態遷移の瞬間に1回だけ駆動指令を送る（この時点で get_task_complete() は false になる）
            drive::motor_drive(params::inserted_position);
            mechanism.current_state = status::INSERTING;
            task_timer.reset();
            std::cout << "差込開始" << std::endl;
        }
        break;
    
    case status::INSERTING:
        if (arduino::get_task_complete()) {
            if (task_timer.elapsed() > 7) {
                mechanism.current_state = status::INSERTED;
                prepare_for_manumal_change();
                task_timer.reset();
                std::cout << "差込完了，3秒待機" << std::endl;
            }
            start_task = false;
        } else {
            inserting();
            task_timer.reset();
        }
        break;

    case status::INSERTED:
        if (task_timer.elapsed() < task_interval) {
            start_task = false; // 3秒経過前のフライングEnterを無効化
            if (task_timer.elapsed() == task_interval) {
                std::cout << "エンターキーを押して動作継続（ぶら下がり開始）" << std::endl;
            }
        } else if (start_task) {
            start_task = false;
            hanging_done = false;
            mechanism.current_state = status::HANGING;
            task_timer.reset();
            std::cout << "ぶら下がり開始" << std::endl;
        }
        break;

    case status::HANGING:
        if (hanging_done) {
            if (task_timer.elapsed() > task_interval) {
                mechanism.current_state = status::NO_LOAD;
                load_release();
                task_timer.reset();
                std::cout << "ぶら下がり完了，3秒待機" << std::endl;
            }
            start_task = false;
        } else {
            hanging();
        }
        break;

    case status::NO_LOAD:
        if (task_timer.elapsed() < task_interval) {
            start_task = false;
            if (task_timer.elapsed() > task_interval) {
                std::cout << "エンターキーを押して動作継続（ぶら下がり開始）" << std::endl;
            }
        } else if (start_task && arduino::get_task_complete()) {
            start_task = false;
            // ★ EXSERTING へ遷移する瞬間に1回だけ引抜指令を送る
            drive::motor_drive(params::min_pos);
            mechanism.current_state = status::EXSERTING; // ★ HANGING から EXSERTING に修正
            task_timer.reset();
            std::cout << "引抜開始" << std::endl;
        }
        break;

    case status::EXSERTING:
        if (arduino::get_task_complete()) {
            mechanism.current_state = status::EXSERTED;
            task_timer.reset();
            start_task = false;
            std::cout << "引抜完了" << std::endl;
        } else {
            exserting();
        }
        break;

    case status::EXSERTED:
        if (task_timer.elapsed() >= task_interval) {
            mechanism.current_state = status::FINISHED;
            task_timer.reset();
            std::cout << "一連動作達成" << std::endl;
        }
        break;

    case status::FINISHED:
        start_task = false;
        if (!finished_logged) {
            finished_logged = true;
        }
        break;

    default:
        std::cout << "機構状態が不明です" << std::endl;
        break;
    }
}