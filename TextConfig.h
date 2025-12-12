//
// Created by Alphazer01214 on 25-12-9.
//

#ifndef TEXTCONFIG_H
#define TEXTCONFIG_H

#include <opencv2/opencv.hpp>
#include <vector>
#include <string>
#include "Utils.h"

struct Text {
    std::string text;
    int fontSize;
    cv::Scalar color;   // BGR
};

static const std::vector<Text> sherri = {{"橘", 180, cv::Scalar(251, 177, 137)},{"雪", 120, cv::Scalar(255, 255, 255)},{"莉", 100, cv::Scalar(255, 255, 255)}};
static const std::vector<Text> ema = {{"樱", 180, cv::Scalar(114,114,114)},{"羽"}, {"艾"}, {"玛"}};
static const std::vector<Text> hiro = {{"二"},{"阶"}, {"堂"}, {"希"}, {"罗"}};

#endif //TEXTCONFIG_H
