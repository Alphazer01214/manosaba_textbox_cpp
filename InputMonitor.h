//
// Created by Alphazer01214 on 25-12-9.
//

#ifndef INPUTMONITOR_H
#define INPUTMONITOR_H

#include <Windows.h>
#include <thread>
#include <atomic>
#include <ctime>
#include <string>
#include <vector>
#include "ImageGenerator.h"


class InputMonitor {
public:
    InputMonitor(std::string fontFileName, std::string bgFileName, std::string charName);
    ~InputMonitor();

    // 需要在独立线程监听
    void run();

private:
    static std::atomic<bool> running;
    static HHOOK hook;
    static ImageGenerator *imgGenPtr;

    static void sendKey(WORD key, bool isKeyDown);
    static void sendSingleKey(WORD key);
    static void sendComboKey(WORD key1, WORD key2);
    static void sendCtrlA();
    static void sendCtrlC();
    static void sendCtrlV();
    static void sendEnter();

    static LRESULT CALLBACK keyboardProc(int hookCode, WPARAM wParam, LPARAM lParam);
    static void execute();
};



#endif //INPUTMONITOR_H
