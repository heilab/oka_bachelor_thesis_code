#include "camera.hpp"
#include <filesystem>

CamRec::~CamRec() {
    release();
}

bool CamRec::init(int camera_id, const std::string& win_name, const std::string& output_file) {  
    cv::utils::logging::setLogLevel(cv::utils::logging::LOG_LEVEL_ERROR);
  
    window_name = win_name;

    cap.open(camera_id, cv::CAP_DSHOW);
    if (!cap.isOpened())
    {
        std::cout << "カメラ(ID:" << camera_id << ")を開けませんでした" << std::endl;
        return false;
    }

    cap.set(cv::CAP_PROP_FOURCC, cv::VideoWriter::fourcc('M', 'J', 'P', 'G'));
    cap.set(cv::CAP_PROP_FPS, TARGET_FPS);

    int frame_width = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_WIDTH));  // フレームの幅
    int frame_height = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_HEIGHT));  // フレームの高さ
    float fps = 30.0;  // FPS

    std::filesystem::path p(output_file);
    if (p.has_parent_path()) {
        std::filesystem::create_directories(p.parent_path());
    }

    int fourcc = cv::VideoWriter::fourcc('m', 'p', '4','v');

    writer.open(output_file, fourcc, fps, cv::Size(frame_width, frame_height), true);
    if(!writer.isOpened()) {
        std::cout << "録画ファイル(" << output_file << ")の作成に失敗しました" << std::endl;
        return false;
    }

    cam_timer.reset();
    written_frames = 0;

    return true;
}

bool CamRec::camrec()
{
    if(!cap.isOpened())
    {
        return false;
    }
    cap >> frame;

    if (frame.empty())
    {
        return false;
    }

    if(writer.isOpened()) {
        long long expected_frames = static_cast<long long>(cam_timer.elapsed() * TARGET_FPS);

        while(written_frames < expected_frames) {
            writer.write(frame);
            written_frames++;
        }
    }

    cv::imshow(window_name, frame);

    return true;
}

void CamRec::release() {
    if (writer.isOpened()) {
        writer.release();
    }
    if (cap.isOpened()) {
        cap.release();
    }
    cv::destroyAllWindows();
}