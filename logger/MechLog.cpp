#include "MechLog.hpp"
#include <filesystem>

bool MechLog::init() {
    std::cout << "実験番号を入力してください" << std::endl;
    std::cin >> exp_number;
    std::string output_foldar = "log/exp_num_" + std::to_string(exp_number) + "/";
    if(!cam1.init(0, "camera 1", output_foldar + "video_cam1.mp4")) {
        return false;
    }
    if(!cam2.init(1, "camera 2", output_foldar + "video_cam2.mp4")) {
        return false;
    }
    // csvファイルの作成
    std::string output_file_name = output_foldar + "data.csv";
    std::filesystem::path p(output_file_name);
    if (p.has_parent_path()) {
        std::filesystem::create_directories(p.parent_path());
    }

    file.open(output_file_name, std::ios::out | std::ios::trunc);
    if (!file.is_open()) {
        std::cout << "CSVファイル(" << output_file_name << ")を開けませんでした" << std::endl;
        return false;
    }
    file << "Time[s],Position[mm],Fx[N],Fy[N],Fz[N],Mx[Nm],My[Nm],Mz[Nm]\n";
    log_timer.reset();
    is_open = true;
    return true;
}

void MechLog::update() {
    cam1.camrec();
    cam2.camrec();

    cv::Mat f1 = cam1.get_frame();
    cv::Mat f2 = cam2.get_frame();

    // 片方が一瞬空になってもウィンドウ自体は必ず描画されるようにする
    cv::Mat r1 = f1.empty() ? cv::Mat::zeros(480, 640, CV_8UC3) : f1;
    cv::Mat r2 = f2.empty() ? cv::Mat::zeros(480, 640, CV_8UC3) : f2;

    if (r1.size() != cv::Size(640, 480)) cv::resize(r1, r1, cv::Size(640, 480));
    if (r2.size() != cv::Size(640, 480)) cv::resize(r2, r2, cv::Size(640, 480));

    cv::Mat combined;
    cv::hconcat(r1, r2, combined);
    cv::imshow("Dual Camera", combined);

    if (!is_open) return;

    force = sensor::get_all_values();

    if (force.size() >= 6) {
        file << std::fixed << std::setprecision(4)
            << log_timer.elapsed() << ","
            << mechanism.get_current_position() << ","
            << force[0] << "," << force[1] << "," << force[2] << ","
            << force[3] << "," << force[4] << "," << force[5] << "\n";
    }
}

void MechLog::close() {
    cam1.release();
    cam2.release();
    if (file.is_open()) {
        file.flush();
        file.close();
    }
    is_open = false;
    cv::destroyAllWindows();
}