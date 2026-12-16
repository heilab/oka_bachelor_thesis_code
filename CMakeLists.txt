cmake_minimum_required(VERSION 3.10)
project(main CXX)

# C++のバージョン指定（必要に応じて14や20に変更）
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# find_package の前にパスを指定する（例: Windowsの場合）
set(OpenCV_DIR "C:/pf/opencv/build")

find_package(OpenCV REQUIRED)

# 2. ビルド対象のソースファイル（.cpp）を列挙
# （ファイルが増えたらここに追加していくのがCMakeの推奨スタイルです）
set(SOURCES
    main.cpp
    drive/drive.cpp
    action/action.cpp
    arduino/arduino.cpp
    sensor/sensor.cpp
    params/params.hpp
    status/status.cpp
    timer/timer.cpp
    task/task.cpp
    logger/MechLog.cpp
    cam/camera.cpp
)

# 3. 実行ファイルの生成設定
add_executable(${PROJECT_NAME} ${SOURCES})

# 4. ヘッダファイル（.hpp）の検索パスを追加
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${OpenCV_INCLUDE_DIRS}
)

# 5. OpenCVライブラリのリンク
target_link_libraries(${PROJECT_NAME} PRIVATE
    ${OpenCV_LIBS}
)