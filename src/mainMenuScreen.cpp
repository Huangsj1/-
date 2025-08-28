#include "mainMenuScreen.h" 
#include "drawing.h"        
#include "button.h"         
#include "draw_curve.h"     
#include "systemState.h"    

extern TFT_eSPI tft;

// --- 第一板块：曲线类型选项 ---
struct CurveConfig {
  const char* name; // 使用 const char* 存储字符串，更节省内存
  int analogInputMin;
  int analogInputMax;
  int sensorInputMin;
  int sensorInputMax;
  int sensorCnt; // 传感器数量
  unsigned int sensorPins[MAX_CHANNELS]; // 传感器引脚数组
  unsigned int sensorPrecision; // 传感器数据精度
};

// --- 硬编码的曲线配置数据 ---
const CurveConfig allCurveConfigs[] = {
  {"Sensor1: Light", 0, 1023, 0, 1023, 2, {2, 3}, 1},
  {"Sensor2: PH", 0, 1023, 0, 14, 2, {4, 5}, 1},
  {"Sensor3: Temp", 0, 1023, 0, 1023, 1, {2}, 1},
  {"Sensor4: Ele", 0, 1023, 0, 1023, 2, {4, 5}, 1},
  {"Sensor5: Orp", 0, 1023, 0, 1023, 2, {2, 3}, 1},
  // 你可以在这里添加更多曲线配置
};
const int sensorNameBias = 8; // 偏移量，用于显示传感器名称的起始位置
const int NUM_TOTAL_CURVE_ITEMS = sizeof(allCurveConfigs) / sizeof(allCurveConfigs[0]); // 总的曲线类型数量
// 曲线类型板块的显示偏移量（和当前选择的类型索引不同，这里是指展示框的偏移量）
int curveTypeDisplayOffset = 0; 


// --- 第二板块：曲线绘制方式选项 ---
const char* drawModeItems[] = {
  "Full  Curve",
  "Local Curve"
};
const int NUM_DRAW_MODE_ITEMS = sizeof(drawModeItems) / sizeof(drawModeItems[0]);

// --- 第三板块：确认选项 (只有一个) ---
const char* confirmItem = "OK";

// --- 菜单板块枚举 ---
enum MenuBlock {
  BLOCK_CURVE_TYPE = 0,
  BLOCK_DRAW_MODE,
  BLOCK_CONFIRM,
  NUM_MENU_BLOCKS // 用于计算板块总数
};

// --- 当前选中的状态变量 ---
MenuBlock currentSelectedBlock = BLOCK_CURVE_TYPE; // 默认选中第一个板块
int currentCurveTypeSelection = 0; // 曲线类型板块的选中项
int currentDrawModeSelection = 0;  // 曲线绘制方式板块的选中项


// --- 页面初始化和绘制函数 ---
/**
 * @brief 初始化主菜单页面。
 * 设置默认选中项和绘制菜单。
 */
void setupMainMenuScreen() {
  currentSelectedBlock = BLOCK_CURVE_TYPE; // 默认选中第一个板块
  currentCurveTypeSelection = 0;          // 默认选中第一个曲线类型
  currentDrawModeSelection = 0;           // 默认选中第一个绘制方式

  drawMenu(); // 绘制初始菜单
}

/**
 * @brief 绘制菜单到屏幕。
 * 根据当前选中的板块和选项绘制背景和字体颜色。
 */
void drawMenu() {
  clearScreen(); // 清空屏幕

  // --- 板块 1: 曲线绘制类型 ---
  // 绘制板块背景
  if (currentSelectedBlock == BLOCK_CURVE_TYPE) {
    tft.fillRoundRect(BLOCK1_X_START, BLOCK1_Y_START, BLOCK1_WIDTH, BLOCK1_HEIGHT, ROUND_RECT_RADIUS, TFT_DARKGREY); // 选中时深灰色背景
  }

  // 绘制曲线类型选项
  tft.setTextSize(1); // 设置字体大小
  int text1XStart = BLOCK1_X_START + DIGITAL_WIDTH;
  // 当前展示的曲线数量
  int actualVisibleCurveItems = min(NUM_TOTAL_CURVE_ITEMS, MAX_VISIBLE_CURVE_ITEMS);
  for (int i = 0; i < actualVisibleCurveItems; i++) {
    int text1YStart = BLOCK1_Y_START + DIGITAL_HEIGHT / 2 + i * (DIGITAL_HEIGHT / 2 * 3);
    // 计算实际在 allCurveConfigs 中的索引
    int itemIndex = curveTypeDisplayOffset + i; 
    tft.setCursor(text1XStart, text1YStart); 
    if (i + curveTypeDisplayOffset == currentCurveTypeSelection) {
      // 如果没有选中当前模块
      if (currentSelectedBlock != BLOCK_CURVE_TYPE) {
        tft.setTextColor(RGB2BGR(TFT_OLIVE));
        tft.print("  ");
      } else {
        // 选中当前模块
        tft.setTextColor(RGB2BGR(TFT_YELLOW)); // 选中项字体变色
        tft.print("> ");
      }
    } else {
      tft.setTextColor(TFT_WHITE); // 非选中项白色
      tft.print("  ");
    }
    tft.println(allCurveConfigs[itemIndex].name); // 使用曲线配置的名称
  }

  // 绘制上下箭头提示（提示当前可滚动）
  drawArrowIndicators();

  // --- 板块 2: 曲线绘制方式选项 ---
  // 绘制板块背景
  if (currentSelectedBlock == BLOCK_DRAW_MODE) {
    tft.fillRoundRect(BLOCK2_X_START, BLOCK2_Y_START, BLOCK2_WIDTH, BLOCK2_HEIGHT, ROUND_RECT_RADIUS, TFT_DARKGREY); // 选中时深灰色背景
  }

  // 绘制曲线绘制方式选项
  tft.setTextSize(1); // 设置字体大小
  int text2XStart = BLOCK2_X_START + DIGITAL_WIDTH;
  for (int i = 0; i < NUM_DRAW_MODE_ITEMS; i++) {
    int text2YStart = BLOCK2_Y_START + DIGITAL_HEIGHT / 2 + i * (DIGITAL_HEIGHT / 2 * 3);
    tft.setCursor(text2XStart, text2YStart);
    if (i == currentDrawModeSelection) {
      // 如果没有选中当前模块
      if (currentSelectedBlock != BLOCK_DRAW_MODE) {
        tft.setTextColor(RGB2BGR(TFT_OLIVE));
        tft.print("  ");
      } else {
        // 选中当前模块
        tft.setTextColor(RGB2BGR(TFT_YELLOW)); // 选中项字体变色
        tft.print("> ");
      }
    } else {
      tft.setTextColor(TFT_WHITE); // 非选中项白色
      tft.print("  ");
    }
    tft.println(drawModeItems[i]);
  }

  // --- 板块 3: 确认选项 ---
  // 绘制板块背景
  if (currentSelectedBlock == BLOCK_CONFIRM) {
    tft.fillRoundRect(BLOCK3_X_START, BLOCK3_Y_START, BLOCK3_WIDTH, BLOCK3_HEIGHT, ROUND_RECT_RADIUS, TFT_DARKGREY); // 选中时深灰色背景
  }

  // 绘制确认选项
  tft.setTextSize(2); // 确认选项字体稍大
  int text3XStart = BLOCK3_X_START + DIGITAL_WIDTH;
  int text3YStart = BLOCK3_Y_START + DIGITAL_HEIGHT / 2;
  tft.setCursor(text3XStart, text3YStart);
  if (currentSelectedBlock == BLOCK_CONFIRM) {
    tft.setTextColor(RGB2BGR(TFT_YELLOW)); // 选中项字体变色
    tft.print("> ");
  } else {
    tft.setTextColor(TFT_WHITE); // 非选中项白色
    tft.print("  ");
  }
  tft.println(confirmItem);
}


/**
 * @brief 绘制箭头指示器，提示用户当前列表是否可滚动。
 */
void drawArrowIndicators() {
  int arrowTopX = BLOCK1_X_START + BLOCK1_WIDTH - 15; // 箭头在板块右侧
  int arrowDY = DIGITAL_HEIGHT / 2; // 箭头的垂直偏移量
  int arrowHeight = 5; // 箭头三角形高度
  int arrowWidth = 6; // 箭头三角形宽度

  // 上箭头
  if (curveTypeDisplayOffset > 0) {
    tft.fillTriangle(arrowTopX, BLOCK1_Y_START + arrowDY,    // 顶部点
                    arrowTopX - arrowWidth / 2, BLOCK1_Y_START + arrowDY + arrowHeight, // 左下点
                    arrowTopX + arrowWidth / 2, BLOCK1_Y_START + arrowDY + arrowHeight, // 右下点
                    TFT_WHITE);
  }
  // 下箭头
  if (curveTypeDisplayOffset + MAX_VISIBLE_CURVE_ITEMS < NUM_TOTAL_CURVE_ITEMS) {
    tft.fillTriangle(arrowTopX, BLOCK1_Y_START + BLOCK1_HEIGHT - arrowDY, // 底部点
                    arrowTopX - arrowWidth / 2, BLOCK1_Y_START + BLOCK1_HEIGHT - arrowDY - arrowHeight, // 左上点
                    arrowTopX + arrowWidth / 2, BLOCK1_Y_START + BLOCK1_HEIGHT - arrowDY - arrowHeight, // 右上点
                    TFT_WHITE);
  }
}


/**
 * @brief 处理主菜单页面上的按钮按下事件。
 * @param buttonValue 按钮的值，1-左键，2-上键，3-下键，4-右键，5-确认键
 */
void handleMainMenuScreenButton(int buttonValue) {
  if (buttonValue == BUTTON_LEFT) {
    // 左键：选择上一个板块
    currentSelectedBlock = (MenuBlock)((currentSelectedBlock - 1 + NUM_MENU_BLOCKS) % NUM_MENU_BLOCKS);
    drawMenu(); // 重新绘制以更新板块背景
  } else if (buttonValue == BUTTON_RIGHT) {
    // 右键：选择下一个板块
    currentSelectedBlock = (MenuBlock)((currentSelectedBlock + 1) % NUM_MENU_BLOCKS);
    drawMenu(); // 重新绘制以更新板块背景
  } else if (buttonValue == BUTTON_UP) {
    // 上键：选择当前板块的上一个选项
    switch (currentSelectedBlock) {
      case BLOCK_CURVE_TYPE:
        // 检查是否需要滚动显示
        if (currentCurveTypeSelection - 1 < curveTypeDisplayOffset) {
          // 如果当前选中项是第一个，但有更多项在上方，则向上滚动
          curveTypeDisplayOffset--;
          // 如果是第一个选项，上移后当前选择的就是最后一个，则当前展示框需要移动到最下面
          if (NUM_TOTAL_CURVE_ITEMS > MAX_VISIBLE_CURVE_ITEMS && curveTypeDisplayOffset < 0) {
            curveTypeDisplayOffset = NUM_TOTAL_CURVE_ITEMS - MAX_VISIBLE_CURVE_ITEMS;
          }
        }
        currentCurveTypeSelection = (currentCurveTypeSelection - 1 + NUM_TOTAL_CURVE_ITEMS) % NUM_TOTAL_CURVE_ITEMS;
        break;
      case BLOCK_DRAW_MODE:
        currentDrawModeSelection = (currentDrawModeSelection - 1 + NUM_DRAW_MODE_ITEMS) % NUM_DRAW_MODE_ITEMS;
        break;
      case BLOCK_CONFIRM:
        break;
    }
    drawMenu(); // 重新绘制以更新选项高亮
  } else if (buttonValue == BUTTON_DOWN) {
    // 下键：选择当前板块的下一个选项
    switch (currentSelectedBlock) {
      case BLOCK_CURVE_TYPE:
        // 检查是否需要滚动显示
        if (currentCurveTypeSelection + 1 >= curveTypeDisplayOffset + MAX_VISIBLE_CURVE_ITEMS) {
          // 如果当前选中项是最后一个，但有更多项在下方，则向下滚动
          curveTypeDisplayOffset++;
          // 如果是最后一个选项，下移后当前选择的就是第一个，则当前展示框需要移动到最上面
          if (NUM_TOTAL_CURVE_ITEMS > MAX_VISIBLE_CURVE_ITEMS && curveTypeDisplayOffset + MAX_VISIBLE_CURVE_ITEMS > NUM_TOTAL_CURVE_ITEMS) {
            curveTypeDisplayOffset = 0;
          }
        }
        currentCurveTypeSelection = (currentCurveTypeSelection + 1) % NUM_TOTAL_CURVE_ITEMS;
        break;
      case BLOCK_DRAW_MODE:
        currentDrawModeSelection = (currentDrawModeSelection + 1) % NUM_DRAW_MODE_ITEMS;
        break;
      case BLOCK_CONFIRM:
        break;
    }
    drawMenu(); // 重新绘制以更新选项高亮
  } else if (buttonValue == BUTTON_OK) {
    // 确认键：根据当前选中的板块执行不同动作
    if (currentSelectedBlock == BLOCK_CONFIRM) {
      // 1.设置当前传感器参数
      setSensorInfo(
        allCurveConfigs[currentCurveTypeSelection].name + sensorNameBias, // 传感器名称
        allCurveConfigs[currentCurveTypeSelection].analogInputMin, // 模拟输入最小值
        allCurveConfigs[currentCurveTypeSelection].analogInputMax, // 模拟输入最大值
        allCurveConfigs[currentCurveTypeSelection].sensorInputMin, // 传感器输入最小值
        allCurveConfigs[currentCurveTypeSelection].sensorInputMax, // 传感器输入最大值
        allCurveConfigs[currentCurveTypeSelection].sensorCnt, // 传感器数量
        (unsigned int*)allCurveConfigs[currentCurveTypeSelection].sensorPins, // 传感器引脚数组
        allCurveConfigs[currentCurveTypeSelection].sensorPrecision // 传感器数据精度
      );

      // 2.设置曲线绘制方式
      switch (currentDrawModeSelection) {
        case 0:
          currentDrawingMode = FULL_CURVE_MODE;
          break;
        case 1:
          currentDrawingMode = LOCAL_CURVE_MODE;
          break;
        default:
          currentDrawingMode = FULL_CURVE_MODE;
          break;
      }
      // 最终，进入曲线绘制页面
      currentSystemState = CURVE_PLOTTING_SCREEN;
      initDrawCurveGraph(); // 初始化曲线绘制
    } else {
      // 如果在其他板块按下确认键，可以定义为选中该板块的当前项（不切换页面）
      // 或者干脆不响应，由用户选择确认板块后再按确认键
      // 这里的示例是，如果在非确认板块按下确认，就切换到确认板块
      currentSelectedBlock = BLOCK_CONFIRM;
      drawMenu();
    }
  }
}