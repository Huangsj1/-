#include "button.h"

// --- 新增全局变量 ---
// 用于跟踪上次读取到的“原始”按钮类型，不考虑稳定时间
// 0: 未按下
// 1: 左键
// 2: 上键
// 3: 下键
// 4: 右键
// 5: 确认键
int lastConfirmedButton = 0;    // 用于存储上一次被确认有效的按钮状态
unsigned long lastButtonConfirmTime = 0; // 记录上次被确认有效的按钮按下的时间
int lastDetectedButton = 0;    // 用于存储上一次检测到的原始按钮状态
unsigned long lastButtonPressTime = 0; // 记录按钮进入某个范围的起始时间
const unsigned long BUTTON_STABLE_TIME = 50; // 按钮稳定所需的时间 (毫秒)

/**
 * @brief 处理按钮按下事件，包含消抖和稳定值确认逻辑。
 * @param buttonValue 按钮的模拟值 (0-1023)。
 * @param handleProcess 处理按钮按下的回调函数，接收按钮类型 (1-5)
 */
void handleButtonPress(int buttonValue, void (*handleProcess)(int)) {
  unsigned long currentTime = millis();

  // --- 1. 第一层消抖：防止快速重复触发按键事件 ---
  // 这层逻辑只在按键动作已被处理后，才在DEBOUNCE_DELAY内忽略新按键
  // 它的目标是限制用户按住按键时的触发频率
  if (lastConfirmedButton != 0 && (currentTime - lastButtonConfirmTime < DEBOUNCE_DELAY)) {
    // 如果有已确认的按键并且在消抖期内，则忽略本次处理
    return;
  }

  // --- 2. 识别当前可能的按键 (原始检测) ---
  int currentDetectedButton = 0; // 0 代表未检测到有效按钮
  if (buttonValue >= BUTTON_THRESHOLD_LEFT_MIN && buttonValue <= BUTTON_THRESHOLD_LEFT_MAX) {
    currentDetectedButton = BUTTON_LEFT; // 左键
  } else if (buttonValue >= BUTTON_THRESHOLD_UP_MIN && buttonValue <= BUTTON_THRESHOLD_UP_MAX) {
    currentDetectedButton = BUTTON_UP; // 上键
  } else if (buttonValue >= BUTTON_THRESHOLD_DOWN_MIN && buttonValue <= BUTTON_THRESHOLD_DOWN_MAX) {
    currentDetectedButton = BUTTON_DOWN; // 下键
  } else if (buttonValue >= BUTTON_THRESHOLD_RIGHT_MIN && buttonValue <= BUTTON_THRESHOLD_RIGHT_MAX) {
    currentDetectedButton = BUTTON_RIGHT; // 右键
  } else if (buttonValue >= BUTTON_THRESHOLD_OK_MIN && buttonValue <= BUTTON_THRESHOLD_OK_MAX) {
    currentDetectedButton = BUTTON_OK; // 确认键
  }
  // 如果 buttonValue > BUTTON_THRESHOLD_DEFAULT_MIN，则 currentDetectedButton 保持为 0 (未按下)

  // --- 3. 稳定值确认逻辑 (核心改进) ---
  if (currentDetectedButton != lastDetectedButton) {
    // 如果当前检测到的原始按钮类型与上一次不同
    // 说明按钮状态发生了变化（可能是按下、释放或从一个按钮到另一个）
    // 重置计时器，开始等待新的类型稳定
    lastButtonPressTime = currentTime;
  }

  // 只有当检测到的是一个有效按钮 (currentDetectedButton != 0)，
  // 并且该按钮类型已经稳定了足够的时间 (BUTTON_STABLE_TIME)，
  // 同时这个按钮与上次成功处理的按钮不同 (避免重复处理同一个按住的按键)，
  // 才会触发动作。
  if (currentDetectedButton != 0 && (currentTime - lastButtonPressTime >= BUTTON_STABLE_TIME) &&
      currentDetectedButton != lastConfirmedButton) { // 新增条件：确保与上次确认的按键不同
    
    // 确认按键已被按下并稳定
    handleProcess(currentDetectedButton);
    lastConfirmedButton = currentDetectedButton; // 更新已确认的按钮
    lastButtonConfirmTime = currentTime;           // 更新按键处理时间，用于第一层消抖
  } else if (currentDetectedButton == 0 && lastConfirmedButton != 0) {
    // 特殊情况：如果当前没有按钮被检测到 (0)，但上次有按钮被确认 (lastConfirmedButton != 0)
    // 这意味着按钮被释放了。此时，我们需要重置 lastConfirmedButton。
    // 这里也可以选择性地添加一个释放按钮的事件处理
    lastConfirmedButton = 0;
    lastButtonConfirmTime = currentTime; // 考虑释放也算一次“事件”
  }


  // --- 4. 更新 lastDetectedButton (始终在函数结束时更新) ---
  // 这使得 `lastDetectedButton` 总是反映上一次 `loop` 循环中检测到的原始按钮状态
  lastDetectedButton = currentDetectedButton;
}



/**
 * @brief 读取按钮的模拟值，包含简单消抖。
 * @return 按钮的模拟值 (0-1023)。
 */
int readButton() {
  int rawValue = analogRead(BUTTON_PIN);
  return rawValue;
}