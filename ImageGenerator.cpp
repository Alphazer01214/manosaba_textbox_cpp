//
// Created by Alphazer01214 on 25-12-8.
//

#include "ImageGenerator.h"

ImageGenerator::ImageGenerator(std::string ftn, std::string bgn, std::string chn) {
    try {
        this->ft = cv::freetype::createFreeType2();
    }catch (cv::Exception ex) {
        std::cerr << ex.what() << std::endl;
        return;
    }
    this->_bgFileName = bgn;
    this->_charName = chn;
    this->_fontFileName = ftn;
    this->_fullFontFilePath = FontPathPrefix + this->_fontFileName;
    std::cout <<"Font path: " << this->_fullFontFilePath << std::endl;

    ft->loadFontData(FontPathPrefix + this->_fontFileName, 0);
    if (!getBackgroundImage()) {
        std::cerr << "Failed to load background" << std::endl;
    }
    if (!getCharacterImage()) {
        std::cerr << "Failed to load character" << std::endl;
    }
    this->layoutScaleFactor = static_cast<double>(1.0*this->_bgImage.cols / 2560);
}
ImageGenerator::~ImageGenerator() = default;

void ImageGenerator::combineImage(cv::Mat &result, cv::Mat &bgImg, cv::Mat &charImg, cv::Point2i charPos) {
    // bg, char, point2i: int position
    bgImg.copyTo(result);

    for (int y = 0; y < charImg.rows; ++y) {
        int outY = charPos.y + y;
        if (outY >= result.rows ||  outY < 0) {
            continue;
        }

        for (int x = 0; x < charImg.cols; ++x) {
            int outX = charPos.x + x;
            if (outX >= result.cols ||  outX < 0) {
                continue;
            }
            cv::Vec4b fgPixel = charImg.at<cv::Vec4b>(y, x); // BGRA
            cv::Vec3b &bgPixel = result.at<cv::Vec3b>(outY, outX);

            double alpha = fgPixel[3] / 255.0;

            bgPixel[0] = bgPixel[0] * (1 - alpha) + fgPixel[0] * alpha;
            bgPixel[1] = bgPixel[1] * (1 - alpha) + fgPixel[1] * alpha;
            bgPixel[2] = bgPixel[2] * (1 - alpha) + fgPixel[2] * alpha;
        }
    }
}

bool ImageGenerator::processImage(cv::Mat &result, std::string text) {
    // charChineseName = toUTF8(charChineseName);
    // text = toUTF8(text);
    // if (this->_bgImage.empty() ||  this->_charImage.empty()) {
    //     return false;
    // }
    combineImage(result, this->_bgImage, this->_charImage, getCharacterPosition(this->_bgImage, this->_charImage));
    if (this->_charName == "sherri") {
        printNameToImage(result, sherri);
    }

    printTextToImage(result, text);
    return true;
}

cv::Point2i ImageGenerator::getCharacterPosition(const cv::Mat &bgImg, const cv::Mat &charImage) {
    int bgXSize = bgImg.cols;
    int bgYSize = bgImg.rows;
    int charXSize = charImage.cols;
    int charYSize = charImage.rows;
    return cv::Point2i(0, bgYSize - charYSize);
}

cv::Point2i ImageGenerator::getNamePosition(const cv::Mat &bgImg) {
    return cv::Point2i(bgImg.cols * NameXFactor, bgImg.rows * NameYFactor);
}

cv::Point2i ImageGenerator::getTextboxPosition(const cv::Mat &bgImg) {
    return cv::Point2i(bgImg.cols * TextboxXFactor, bgImg.rows * TextboxYFactor);
}
bool ImageGenerator::getBackgroundImage() {
    int index = randInt(1, 16);
    this->_fullBgFilePath = BackgroundPathPrefix + this->_bgFileName + std::to_string(index) + ".png";
    std::cout<<"Bg path: "<<this->_fullBgFilePath<<std::endl;
    this->_bgImage = cv::imread(this->_fullBgFilePath);
    if (this->_bgImage.empty()) {
        return false;
    }
    std::cout<<"Bg X="<<this->_bgImage.cols<<" Bg Y="<<this->_bgImage.rows<<std::endl;
    return true;
}

bool ImageGenerator::getCharacterImage() {
    int index = randInt(1, 7);
    std::string strIndex = std::to_string(index);
    this->_fullCharFilePath = CharacterPathPrefix + this->_charName + " (" + strIndex + ").png";
    std::cout<<"[ImageGenerator.getCharacterImage] Character path: "<<this->_fullCharFilePath<<std::endl;
    cv::Mat tmp = cv::imread(this->_fullCharFilePath, cv::IMREAD_UNCHANGED);
    if (tmp.empty()) {
        return false;
    }
    this->_charImage = resize(tmp, CharImageScaleFactor, CharImageScaleFactor);
    std::cout<<"[ImageGenerator.getCharacterImage] Charactor X="<<this->_charImage.cols<<" Charactor Y="<<this->_charImage.rows<<std::endl;
    return true;
}

void ImageGenerator::printTextToImage(cv::Mat &result, std::string &text) {
    // putText(Mat, text, Point, fontHeight, color(scalar), thickness, lint_type)
    // text = toUTF8(text);
    // int textboxAtX = this->_bgImage.cols * TextboxXFactor;
    // int textboxAtY = this->_bgImage.rows * TextboxYFactor;
    int textLenFactor = 1;
    if (text.length() < 233) {
        textLenFactor = 2;
    }
    int textboxLenX = static_cast<int>(this->_bgImage.cols * TextboxXScaleFactor);
    int textboxLenY = static_cast<int>(this->_bgImage.rows * TextboxYScaleFactor);
    int fontSize = static_cast<int>(60 * layoutScaleFactor);   // 暂定
    std::cout<<"[ImageGenerator.printTextToImage] Textbox Config: "<<textboxLenX<<"x"<<textboxLenY<<std::endl;
    std::cout<<"[ImageGenerator.printTextToImage] Text length: "<<text.length()<<std::endl;
    std::vector<std::string> lines = getLinesFT(this->ft, text, fontSize * textLenFactor, textboxLenX);
    cv::Point2i currPos = getTextboxPosition(result);
    for (const auto& line: lines) {
        std::cout << "[ImageGenerator.printTextToImage] Print text:"<<line<<" at"<<currPos.x<<","<<currPos.y<<std::endl;
        this->ft->putText(result, line, currPos, fontSize * textLenFactor, cv::Scalar(255, 255, 255), -1, cv::LINE_AA, false);
        currPos.y += fontSize;
    }
}

void ImageGenerator::printNameToImage(cv::Mat &result, const std::vector<Text> &name) {
    cv::Point2i basePos = getNamePosition(result);
    for (const auto&[text, fontSize, color]: name) {
        std::cout<<"[ImageGenerator.printNameToImage] Print "<<text<<" at "<<(basePos + cv::Point2i(0, NameMaxHeight - fontSize)).x<<","<<(basePos + cv::Point2i(0, NameMaxHeight - fontSize)).y<<std::endl;
        this->ft->putText(result, text, basePos + cv::Point2i(0, NameMaxHeight - fontSize), static_cast<int>(fontSize * this->layoutScaleFactor), color, -1, cv::LINE_AA, false);
        basePos += cv::Point2i(static_cast<int>(fontSize * layoutScaleFactor + 1), 0);
    }
}

void ImageGenerator::refresh() {
    if (!getBackgroundImage()) {
        std::cerr << "Failed to load background" << std::endl;
    }
    if (!getCharacterImage()) {
        std::cerr << "Failed to load character" << std::endl;
    }
}


void ImageGenerator::dbgShowImage() {
    if (this->_bgImage.empty()) {
        std::cerr << "bg image is empty" << std::endl;
        return;
    }
    if (this->_charImage.empty()) {
        std::cerr << "character image is empty" << std::endl;
        return;
    }
    cv::imshow("bg image", this->_bgImage);
    cv::imshow("character image", this->_charImage);
    cv::waitKey(0);
}

void ImageGenerator::dbgShowImage(const cv::Mat &result) {
    cv::imshow("result", result);
    cv::waitKey(0);
}

