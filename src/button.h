#ifndef BUTTON_H
#define BUTTON_H

#include <Arduino.h>

// 按钮配置引脚
#define BUTTON_PIN A1 // 按钮连接到数字引脚A1

// 5个按钮的编号
#define BUTTON_DEFAULT 0 // 未按下按钮
#define BUTTON_LEFT 1    // 左键
#define BUTTON_UP 2      // 上键
#define BUTTON_DOWN 3    // 下键
#define BUTTON_RIGHT 4   // 右键
#define BUTTON_OK 5      // 确认键

// 5个按钮的电平范围
// 左键在 0-50
#define BUTTON_THRESHOLD_LEFT_MIN 0
#define BUTTON_THRESHOLD_LEFT_MAX 50
// 上键在 120-180
#define BUTTON_THRESHOLD_UP_MIN 120
#define BUTTON_THRESHOLD_UP_MAX 180
// 下键在 300-360
#define BUTTON_THRESHOLD_DOWN_MIN 300
#define BUTTON_THRESHOLD_DOWN_MAX 360
// 右键在 480-550
#define BUTTON_THRESHOLD_RIGHT_MIN 480
#define BUTTON_THRESHOLD_RIGHT_MAX 540
// 确认键在 700-780
#define BUTTON_THRESHOLD_OK_MIN 720
#define BUTTON_THRESHOLD_OK_MAX 780
// 未按下按钮时的最低值
#define BUTTON_THRESHOLD_DEFAULT_MIN 850

// 按钮消抖时间 (毫秒)
#define DEBOUNCE_DELAY 200

extern unsigned long lastButtonPressTime; // 记录上次按钮按下的时间

extern int readButton(); // 声明读取按钮的函数

void handleButtonPress(int buttonValue, void (*handleProcess)(int));

#endif