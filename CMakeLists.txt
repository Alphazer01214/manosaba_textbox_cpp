cmake_minimum_required(VERSION 3.31)
project(manosaba_textbox_cpp)

set(CMAKE_CXX_STANDARD 23)
add_compile_options(/utf-8)

find_package(OpenCV REQUIRED)
add_executable(manosaba_textbox_cpp
        main.cpp
        ImageGenerator.cpp
        Utils.h
        TextConfig.h
        InputMonitor.cpp
        InputMonitor.h
)

target_link_libraries(manosaba_textbox_cpp PRIVATE ${OpenCV_LIBS})