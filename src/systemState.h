#ifndef SYSTEM_STATE_H
#define SYSTEM_STATE_H

// --- 系统状态管理 ---
enum SystemState {
  FIRST_SCREEN, // 初始页面
  MAIN_MENU_SCREEN,   // 列表选项页面
  CURVE_PLOTTING_SCREEN // 绘制曲线页面
};

extern SystemState currentSystemState; // 当前系统状态

#endif
