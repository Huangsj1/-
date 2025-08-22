#ifndef FIRST_SCREEN_H
#define FIRST_SCREEN_H

#define DEFAULT_FIRST_SCREEN_X 10 // 初始页面文字的默认X坐标
#define DEFAULT_FIRST_SCREEN_Y 10 // 初始页面文字的默认Y坐标

// --- 函数声明 ---
void setupFirstScreen();
void handleFirstScreenButton(int buttonValue);
void updateFirstScreen(int direction);

#endif
