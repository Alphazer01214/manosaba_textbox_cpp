//
// Created by Alphazer01214 on 25-12-8.
//

#ifndef IMAGEGENERATOR_H
#define IMAGEGENERATOR_H
#include <string>
#include <vector>
#include <utility>
#include <opencv2/opencv.hpp>
#include <opencv2/freetype.hpp>
#include "Utils.h"
#include "TextConfig.h"


const std::string BackgroundPathPrefix = "assets/backgrounds/";    // 前面不加 / 才是相对路径
const std::string CharacterPathPrefix = "assets/characters/";
const std::string FontPathPrefix = "assets/fonts/";

constexpr double LayoutScaleFactor = 1.0;
constexpr double CharImageScaleFactor = static_cast<double>(1.0);
constexpr double NameXFactor = static_cast<double>(1.0*770/2560);
constexpr double NameYFactor = static_cast<double>(1.0*80/834);
constexpr double TextboxXFactor = static_cast<double>(1.0*750/2560);
constexpr double TextboxYFactor = static_cast<double>(1.0*350/834);
constexpr double TextboxXScaleFactor = static_cast<double>(1.0*1750/2560);
constexpr double TextboxYScaleFactor = static_cast<double>(1.0*400/834);
constexpr int NameMaxHeight = 180;

enum class Characters {
    SHELLI
};

struct LayoutConfig {
    int bgOriLenX = 2560;
    int bgOriLenY = 834;
    int charOriAtX;
    int charOriAtY;
    int charOriLen = 700;   // 由于是正方形
    int textboxOriAtX = 750;
    int textboxOriAtY = 400;
    int textboxOriLenX = 1750;
    int textboxOriLenY = 400;
    int nameOriAtX = 800;
    int nameOriAtY = 130;
};

struct Name {
    std::vector<std::string> names;
    std::vector<int> fontSizes;
    std::vector<cv::Scalar> colors;
};

class ImageGenerator {
public:
    ImageGenerator(std::string fontFileName, std::string bgFileName, std::string charName);
    ~ImageGenerator();
    // bool init(std::string imagePath);
    bool processImage(cv::Mat &result, std::string text);
    void refresh();   // 更新图片
    void dbgShowImage();
    void dbgShowImage(const cv::Mat &result);

private:
    cv::Ptr<cv::freetype::FreeType2> ft;
    std::string _fontFileName;
    std::string _bgFileName;
    std::string _charFileName;
    std::string _charName;
    std::string _bgName;
    std::string _fullFontFilePath;
    std::string _fullBgFilePath;
    std::string _fullCharFilePath;
    cv::Mat _bgImage;
    cv::Mat _charImage;
    cv::Point2i getCharacterPosition(const cv::Mat &bgImg, const cv::Mat &charImage);
    cv::Point2i getNamePosition(const cv::Mat &bgImg);
    cv::Point2i getTextboxPosition(const cv::Mat &bgImg);
    double layoutScaleFactor;
    bool getBackgroundImage();
    bool getCharacterImage();
    void combineImage(cv::Mat &result, cv::Mat &bgImg, cv::Mat &charImg, cv::Point2i charPos = cv::Point2i(0, 0));
    // cv::Mat processName(std::string name, cv::Point2i namePos = cv::Point2i(780, 145));
    void printTextToImage(cv::Mat &result, std::string &text);      // 包括获取矩形区域并打印消息的文字
    void printNameToImage(cv::Mat &result, const std::vector<Text> &name);    // 包括获取名字各字内容和它的属性(大小、颜色）
};



#endif //IMAGEGENERATOR_H
