//
// Created by Alphazer01214 on 25-12-8.
//

#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <random>
#include <Windows.h>
#include <opencv2/opencv.hpp>
#include "TextConfig.h"

inline int randInt(const int min, const int max) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(min, max);
    return dis(gen);
}

inline std::string toUTF8(const std::string& local)
{
    // 本地编码 → UTF-16
    int wlen = MultiByteToWideChar(CP_ACP, 0, local.c_str(), -1, NULL, 0);
    std::wstring wbuf(wlen, 0);
    MultiByteToWideChar(CP_ACP, 0, local.c_str(), -1, &wbuf[0], wlen);

    // UTF-16 → UTF-8
    int u8len = WideCharToMultiByte(CP_UTF8, 0, wbuf.c_str(), -1, NULL, 0, NULL, NULL);
    std::string utf8(u8len, 0);
    WideCharToMultiByte(CP_UTF8, 0, wbuf.c_str(), -1, &utf8[0], u8len, NULL, NULL);

    return utf8;
}

inline cv::Mat resize(cv::Mat src, int x_factor, int y_factor) {
    cv::Mat res;
    cv::resize(src, res, cv::Size(), x_factor, y_factor, cv::INTER_LINEAR);
    return res;
}

inline void initTextConfig(std::vector<Text> &text) {
    for (auto &t:  text) {
        t.text = toUTF8(t.text);
    }
}

// inline int findFontSize(int rectXLen, int rectYLen, std::vector<std::string> &lines) {
//
// }

inline std::vector<std::string> getLines(const std::string &text, int fontSize, int maxXLen) {
    std::vector<std::string> lines;
    std::string tmp;
    int maxLineLen = maxXLen / fontSize;
    for (auto ch: text) {
        if (ch != '\n' && tmp.length() <= maxLineLen) {
            tmp += ch;
        }else if (ch == '\n' && tmp.length() == 0){
            // strip()
            continue;
        }else {
            // \n
            lines.push_back(tmp);
            tmp.clear();
        }
    }
    return lines;
}

inline std::vector<std::string> getLinesFT(
        cv::Ptr<cv::freetype::FreeType2> ft,
        const std::string &text,
        int fontSize,
        int maxWidth)
{
    std::vector<std::string> lines;
    std::string current;

    for (size_t i = 0; i < text.size();)
    {
        // UTF-8 逐字符读取（安全）
        unsigned char c = text[i];
        int len = 1;
        if (c >= 0xF0) len = 4;
        else if (c >= 0xE0) len = 3;
        else if (c >= 0xC0) len = 2;

        std::string ch = text.substr(i, len);
        i += len;

        if (ch == "\n") {
            lines.push_back(current);
            current.clear();
            continue;
        }

        std::string test = current + ch;

        int baseline = 0;
        cv::Size size = ft->getTextSize(test, fontSize, -1, &baseline);

        if (size.width > maxWidth) {
            lines.push_back(current);
            current = ch;  // 新行从 ch 开始
        }
        else {
            current = test;
        }
    }

    if (!current.empty())
        lines.push_back(current);

    return lines;
}

inline std::string getTextFromClipboard() {
    if (!OpenClipboard(nullptr)) {
        return "";
    }
    HANDLE hData = GetClipboardData(CF_UNICODETEXT);   // 标准格式：unicodetext, bitmap, 其中unicodetext 是 UTF-16
    if (hData == nullptr) {
        CloseClipboard();
        return "";
    }
    // read UTF-16
    wchar_t *cbContent = static_cast<wchar_t*>(GlobalLock(hData));    // lock 全局内存获取handle所在的pointer
    if (cbContent == nullptr) {
        CloseClipboard();
        return "";
    }
    std::wstring wstr(cbContent);
    GlobalUnlock(hData);
    CloseClipboard();
    // Convert wstring (UTF-16) to string (UTF-8)
    int size_needed = WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), nullptr, 0, nullptr, nullptr);
    std::string strTo(size_needed, 0);
    WideCharToMultiByte(CP_UTF8, 0, &wstr[0], static_cast<int>(wstr.size()), &strTo[0], size_needed, nullptr, nullptr);
    return strTo;
}

inline void setClipboardImage(cv::Mat &img) {
    if (img.empty()) {
        return;
    }
    cv::Mat res;
    if (img.channels() == 4) {
        // 存在 alpha，单独处理
        cv::cvtColor(img, res, cv::COLOR_BGRA2BGR);     // 直接转换
    }else {
        // BGR 直接 clone
        res = img.clone();
    }
    // Windows 坐标系Y轴向上
    // 为了 fit 傻逼坐标系， 需要颠倒上下
    cv::flip(res, res, 0);
    // 创建 bitmap
    BITMAPINFOHEADER bi = {0};             // header
    bi.biSize = sizeof(BITMAPINFOHEADER);  // 结构体大小
    bi.biWidth = res.cols;                 // 宽度（像素）
    bi.biHeight = res.rows;                // 高度（正数表示Bottom-Up）
    bi.biPlanes = 1;                       // 必须为1
    bi.biBitCount = 24;                    // 每像素24位（BGR各8位）
    bi.biCompression = BI_RGB;             // 无压缩
    // 不明所以的内存对齐
    int rowBytes = (res.cols * 3 + 3) & ~3;
    bi.biSizeImage = rowBytes * res.rows;
    // 不明所以的全局内存分配
    HGLOBAL hMem = GlobalAlloc(GHND, sizeof(BITMAPINFOHEADER) + bi.biSizeImage);   // 分配 header 信息 + 图片大小的内存
    if (hMem == nullptr) {
        return;
    }
    LPBYTE pData = static_cast<LPBYTE>(GlobalLock(hMem));
    // 4. 复制头信息
    memcpy(pData, &bi, sizeof(BITMAPINFOHEADER));

    // 5. 复制像素数据 (处理对齐)
    LPBYTE pPixels = pData + sizeof(BITMAPINFOHEADER);
    if (res.isContinuous() && rowBytes == res.cols * 3) {
        memcpy(pPixels, res.data, bi.biSizeImage);
    } else {
        for (int i = 0; i < res.rows; ++i) {
            memcpy(pPixels + i * rowBytes, res.ptr(i), res.cols * 3);
        }
    }
    GlobalUnlock(hMem);
    // 6. 写入剪贴板
    if (OpenClipboard(nullptr)) {
        EmptyClipboard();
        SetClipboardData(CF_DIB, hMem);
        CloseClipboard();
    } else {
        GlobalFree(hMem);
    }
}


#endif //UTILS_H
