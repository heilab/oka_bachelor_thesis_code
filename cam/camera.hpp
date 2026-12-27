# pragma once

#include <C:/pf/opencv/build/include/opencv2/opencv.hpp>
#include <opencv2/core/utils/logger.hpp>
#include "timer/timer.hpp"

class CamRec
{
private:
    cv::VideoCapture cap;
    cv::Mat frame;
    cv::VideoWriter writer;
    timer cam_timer;

    std::string window_name;
    
    long long written_frames = 0;
    static constexpr double TARGET_FPS = 60.0;

public:
    CamRec() = default;
    ~CamRec();

    const cv::Mat& get_frame() const { return frame; };
    // camera.hpp の public に追加
    void reset_timer();
    bool init(int camera_id, const std::string& win_name, const std::string& output_file);
    bool camrec();
    void release();
};