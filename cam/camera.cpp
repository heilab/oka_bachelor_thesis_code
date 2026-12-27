#include "camera.hpp"
#include <filesystem>

CamRec::~CamRec() {
    release();
}

void CamRec::reset_timer() {
    cam_timer.reset();
    written_frames = 0;
}

bool CamRec::init(int camera_id, const std::string& win_name, const std::string& output_file) {  
    cv::utils::logging::setLogLevel(cv::utils::logging::LOG_LEVEL_ERROR);
  
    window_name = win_name;

    // 2台同時接続時の安定性のため、CAP_MSMF（Windows標準）または CAP_DSHOW で開く
    cap.open(camera_id, cv::CAP_DSHOW);
    if (!cap.isOpened())
    {
        std::cout << "カメラ(ID:" << camera_id << ")を開けませんでした" << std::endl;
        return false;
    }

    

    cap.set(cv::CAP_PROP_FOURCC, cv::VideoWriter::fourcc('M', 'J', 'P', 'G'));
    cap.set(cv::CAP_PROP_FRAME_WIDTH, 1920);  // 1920x1080 にする場合は 1920
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, 1080);  // 1920x1080 にする場合は 1080
    cap.set(cv::CAP_PROP_FPS, TARGET_FPS);

    // 最初の数フレームを読み捨ててカメラの露出・ストリームを安定させる
    for (int i = 0; i < 5; ++i) {
        cap >> frame;
    }

    int frame_width = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_WIDTH));
    int frame_height = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_HEIGHT));
    std::cout << window_name << " 起動完了 (" << frame_width << "x" << frame_height << ")" << std::endl;

    std::filesystem::path p(output_file);
    if (p.has_parent_path()) {
        std::filesystem::create_directories(p.parent_path());
    }

    int fourcc = cv::VideoWriter::fourcc('m', 'p', '4', 'v');
    writer.open(output_file, fourcc, TARGET_FPS, cv::Size(frame_width, frame_height), true);
    if (!writer.isOpened()) {
        std::cout << "録画ファイル(" << output_file << ")の作成に失敗しました" << std::endl;
        return false;
    }

    cam_timer.reset();
    written_frames = 0;

    return true;
}

bool CamRec::camrec()
{
    if (!cap.isOpened()) return false;

    cap >> frame;
    if (frame.empty()) return false;

    if (writer.isOpened()) {
        long long expected_frames = static_cast<long long>(cam_timer.elapsed() * TARGET_FPS);
        while (written_frames < expected_frames) {
            writer.write(frame);
            written_frames++;
        }
    }

    return true;
}

void CamRec::release() {
    if (writer.isOpened()) {
        writer.release();
    }
    if (cap.isOpened()) {
        cap.release();
    }
}