#include "buttonHandler.h"
#include "systemState.h"
#include "firstScreen.h"
#include "mainMenuScreen.h"

/**
 * @brief 根据当前系统状态处理按钮按下事件
 * @param buttonValue 按钮的值，1-左键，2-上键，3-下键，4-右键，5-确认键
 */
void handleButtonProcess(int buttonValue) {
  // 根据当前系统状态和按钮值执行操作
  switch (currentSystemState) {
    // 1. 第一个页面：初始页面
    case FIRST_SCREEN:
      handleFirstScreenButton(buttonValue); // 处理 "Hello World!" 页面上的按钮事件
      break;
    // 2. 第二个页面：主菜单
    case MAIN_MENU_SCREEN:
      handleMainMenuScreenButton(buttonValue); // 处理主菜单页面上的按钮事件
      break;
    // 3. 第三个页面：曲线绘制页面
    case CURVE_PLOTTING_SCREEN:
      // 在曲线绘制页面，可以定义其他按钮行为，例如按下确认键返回菜单
      // if (buttonValue >= BUTTON_THRESHOLD_OK_MIN && buttonValue <= BUTTON_THRESHOLD_OK_MAX) {
      //   currentSystemState = MAIN_MENU_SCREEN;
      //   setupMainMenuScreen();
      //   Serial.println("曲线绘制: 返回主菜单");
      // }
      // 注意：如果曲线绘制很耗时，这里可能需要更复杂的逻辑来处理返回
      break;
  }
}