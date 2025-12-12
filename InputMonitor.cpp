//
// Created by Alphazer01214 on 25-12-9.
//

#include "InputMonitor.h"
#include "Utils.h"

// 全局
HHOOK InputMonitor::hook = nullptr;
std::atomic<bool> InputMonitor::running = false;
ImageGenerator *InputMonitor::imgGenPtr = nullptr;

InputMonitor::InputMonitor(std::string fontFileName, std::string bgFileName, std::string charName) {
    imgGenPtr = new ImageGenerator(fontFileName, bgFileName, charName);
}

InputMonitor::~InputMonitor() {
    if (imgGenPtr) {
        delete imgGenPtr;
    }
    if (hook) {
        UnhookWindowsHookEx(hook);
    }
}

void InputMonitor::run() {
    hook = SetWindowsHookEx(WH_KEYBOARD_LL, keyboardProc, GetModuleHandle(nullptr), 0);
    if (!hook) {
        std::cerr<<"No hook"<<std::endl;
        return;
    }
    std::cout<<"Input monitor started"<<std::endl;
    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    UnhookWindowsHookEx(hook);
}

void InputMonitor::sendKey(WORD key, bool isKeyDown) {
    // 发送按键事件需要press->release
    // UINT SendInput(
    //   [in] UINT    cInputs,
    //   [in] LPINPUT pInputs,
    //   [in] int     cbSize
    // );
    INPUT input = {0};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = key;
    input.ki.dwFlags = isKeyDown ? 0 : KEYEVENTF_KEYUP;
    SendInput(1, &input, sizeof(INPUT));
}

void InputMonitor::sendSingleKey(WORD key) {
    INPUT input[2] = {0};
    ZeroMemory(input, sizeof(input));
    input[0].type = INPUT_KEYBOARD;
    input[0].ki.wVk = key;
    input[1].type = INPUT_KEYBOARD;
    input[1].ki.wVk = key;
    input[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, input, sizeof(INPUT));
}

void InputMonitor::sendComboKey(WORD key1, WORD key2) {
    INPUT input[4] = {};
    ZeroMemory(input, sizeof(input));
    input[0].type = INPUT_KEYBOARD;
    input[0].ki.wVk = key1;
    input[1].type = INPUT_KEYBOARD;
    input[1].ki.wVk = key2;
    input[2].type = INPUT_KEYBOARD;
    input[2].ki.wVk = key1;
    input[2].ki.dwFlags = KEYEVENTF_KEYUP;
    input[3].type = INPUT_KEYBOARD;
    input[3].ki.wVk = key2;
    input[3].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(4, input, sizeof(INPUT));
}


void InputMonitor::sendCtrlA() {
    sendComboKey(VK_CONTROL, 'A');
}

void InputMonitor::sendCtrlC() {
    sendComboKey(VK_CONTROL, 'C');
}

void InputMonitor::sendCtrlV() {
    sendComboKey(VK_CONTROL, 'V');
}

void InputMonitor::sendEnter() {
    sendSingleKey(VK_RETURN);
}


LRESULT InputMonitor::keyboardProc(int hookCode, WPARAM wParam, LPARAM lParam) {
    // 需要注意这是 static, 不包含 this，因为需要传给 Windows
    // 因此不能调用类内成员，除非是 static 的。
    if (hookCode == HC_ACTION) {
        // 按键消息有效，开始处理
        KBDLLHOOKSTRUCT *keyHookStruct = reinterpret_cast<KBDLLHOOKSTRUCT *>(lParam);
        if (keyHookStruct->flags & LLKHF_INJECTED) {
            // 如果是 sendKey 产生的按键事件，就不要继续执行
            return CallNextHookEx(hook, hookCode, wParam, lParam);
        }
        if (wParam == WM_KEYDOWN) {
            if (keyHookStruct->vkCode == VK_RETURN) {
                // 按键触发且是按下 enter
                if (!running) {
                    // 没在运行，那就开始
                    running = true;
                    std::thread(execute).detach();
                    return 1;   // 返回 1 按键被拦截，不传递到当前窗口中
                }
            }
            if (keyHookStruct->vkCode == VK_ESCAPE) {
                // 退出
                std::cout << "[InputMonitor] Stop." << std::endl;
                // 发送 WM_QUIT 消息
                // 这会导致 run() 函数中的 GetMessage 返回 0，从而跳出 while 循环
                PostQuitMessage(0);
                return 1;   // 拦截
            }
        }
    }
    return CallNextHookEx(hook, hookCode, wParam, lParam);    // 非enter或其他情况，不做处理
}

void InputMonitor::execute() {
    Sleep(23);
    sendCtrlA();
    Sleep(23);
    sendCtrlC();
    Sleep(23);
    std::string text = getTextFromClipboard();
    std::cout<<"[InputMonitor.execute] Read clipboard: "<<text<<", text length: "<<text.length()<<std::endl;
    if (text.length() > 896 || text.empty()) {
        // 没有文本或文本过长，那就正常按下 enter 就是了
        running = false;
        sendCtrlV();
        Sleep(23);
        sendEnter();
        return;
    }
    if (imgGenPtr) {
        imgGenPtr->refresh();
        // 有 imggen, 就开始图像操作
        cv::Mat res;
        if (imgGenPtr->processImage(res, text) && !res.empty()) {
            std::cout<<"[InputMonitor.execute] Image processed: "<<text<<std::endl;
            setClipboardImage(res);
            Sleep(64);
            sendCtrlV();
            Sleep(89);
            sendEnter();
        }else {
            std::cerr<<"[InputMonitor.execute] Failed to process image: "<<text<<std::endl;
        }
    }
    Sleep(66);
    running = false;
}