#include "firstScreen.h"
#include "button.h"
#include "drawing.h"
#include "mainMenuScreen.h"
#include "systemState.h"
#include "bitMap.h"

// --- 初始文字使用的是bitMap中的中文 ---
int firstScreenTextX = DEFAULT_FIRST_SCREEN_X; // 初始文字位置
int firstScreenTextY = DEFAULT_FIRST_SCREEN_Y; // 初始文字位置

/**
 * @brief 初始化初始页面。
 */
void setupFirstScreen() {
  clearScreen();
  firstScreenTextX = BOARD_WIDTH / 2 - CHAR_WIDTH / 2; // 居中计算文字位置
  firstScreenTextY = BOARD_HEIGHT / 2 - CHAR_HEIGHT / 2; // 重置文字位置
  drawChineseChar(firstScreenTextX, firstScreenTextY, bitmap_bytes, TFT_WHITE, TFT_BLACK); // 打印初始文字
}

/**
 * @brief 处理初始页面上的按钮按下事件
 * @param buttonValue 按钮的值，1-左键，2-上键，3-下键，4-右键，5-确认键
 */
void handleFirstScreenButton(int buttonValue) {
  if (buttonValue == BUTTON_OK) {
    // 确认键：进入主菜单
    currentSystemState = MAIN_MENU_SCREEN;
    setupMainMenuScreen(); // 设置并绘制主菜单
  } else {
    // 其他按钮：更新初始页面上的文字位置
    updateFirstScreen(buttonValue);
  }
}

/**
 * @brief 更新初始页面上的文字位置
 * @param direction 1为左移，2为上移，3为下移，4为右移
 */
void updateFirstScreen(int direction) {
  clearScreen();
  // 更新文字位置
  if (direction == BUTTON_LEFT) {
    firstScreenTextX -= 10; // 左移10像素
  } else if (direction == BUTTON_UP) {
    firstScreenTextY -= 10; // 上移10像素
  } else if (direction == BUTTON_DOWN) {
    firstScreenTextY += 10; // 下移10像素
  } else if (direction == BUTTON_RIGHT) {
    firstScreenTextX += 10; // 右移10像素
  }

  // 确保文字位置不超出屏幕边界
  if (firstScreenTextX < 0) firstScreenTextX = 0;
  if (firstScreenTextY < 0) firstScreenTextY = 0;
  if (firstScreenTextX + CHAR_WIDTH > tft.width()) {
    firstScreenTextX = tft.width() - CHAR_WIDTH;
  }
  if (firstScreenTextY + CHAR_HEIGHT > tft.height()) {
    firstScreenTextY = tft.height() - CHAR_HEIGHT;
  }
  drawChineseChar(firstScreenTextX, firstScreenTextY, bitmap_bytes, TFT_WHITE, TFT_BLACK);
}