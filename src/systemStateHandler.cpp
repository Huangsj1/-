#include "systemState.h"
#include "draw_curve.h"

/**
 * @brief 处理系统状态，根据当前状态执行不同的逻辑
 */
void handleSystemState() {
  // 根据当前系统状态执行不同的逻辑
  switch (currentSystemState) {
    case FIRST_SCREEN:
      // 在这个状态下，主要由 handleButtonPress() 来更新屏幕和切换状态
      break;
    case MAIN_MENU_SCREEN:
      // 在这个状态下，主要由 handleButtonPress() 来更新菜单和切换状态
      break;
    case CURVE_PLOTTING_SCREEN:
      // 在绘制曲线页面，持续调用你的曲线绘制函数
      sampleAndDrawCurves();
      break;
  }
}