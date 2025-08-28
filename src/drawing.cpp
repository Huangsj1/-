#include "drawing.h"
#include "data_handler.h" // 需要访问sensorValues数组和mapValue函数
#include "config.h"       // 包含宏定义

// 定义TFT_eSPI对象
TFT_eSPI tft; // 定义全局tft对象

// --- 当前传感器配置 ---
SensorConfig currentSensorConfig = {
  DEFAULT_SENSOR_NAME,
  Y_SCALE_MIN,
  Y_SCALE_MAX, 
  Y_AXIS_MIN,
  Y_AXIS_MAX,
  1,
  {DEFAULT_SENSOR_PIN, 0},
  SENSOR_VALUE_DIGITS
};

/**
 * @brief 设置传感器信息，包括名称、输入范围、实际数据范围 和 引脚
 * @param name 传感器名称
 * @param inputMin 模拟输入的最小值
 * @param inputMax 模拟输入的最大值
 * @param sensorMin 实际数据的最小值
 * @param sensorMax 实际数据的最大值
 * @param sensorCnt 使用的引脚数量
 * @param pins 传感器引脚数组
 * @param precision 传感器数据精度
 */
void setSensorInfo(const char* name, float inputMin, float inputMax, float sensorMin, float sensorMax, int sensorCnt, unsigned int pins[], unsigned int precision) {
  currentSensorConfig.sensorName = name;
  currentSensorConfig.sensorInputMin = sensorMin;
  currentSensorConfig.sensorInputMax = sensorMax;
  currentSensorConfig.analogInputMin = inputMin;
  currentSensorConfig.analogInputMax = inputMax;
  currentSensorConfig.sensorPrecision = precision;
  currentSensorConfig.sensorCnt = sensorCnt;
  
  // 复制引脚数组
  for (int i = 0; i < sensorCnt; i++) {
    currentSensorConfig.sensorPin[i] = pins[i];
  }
}

/**
 * @brief 主要绘制函数：根据当前绘图模式绘制曲线
 * @param isFullPoints 数组是否满点
 */
void renderGraph(bool isFullPoints) {
  // 根据当前绘图模式绘制曲线
  if (currentDrawingMode == FULL_CURVE_MODE) {
    drawFullCurve(isFullPoints); // 绘制完整曲线
  } else if (currentDrawingMode == LOCAL_CURVE_MODE) {
    drawLocalCurve(isFullPoints); // 绘制局部曲线
  }
}

/**
 * @brief 绘制局部曲线
 * @param isFullPoints 数组是否满点
 */
void drawFullCurve(bool isFullPoints) {
  if (isFullPoints) {
    // 如果数组已满，压缩数据后再绘制
    clearScreen(); // 清屏
    drawGraphFrame(); // 重新绘制框架
    drawAllCurves();  // 绘制所有曲线
    drawValueLabels(); // 绘制值标签
  } else {
    // 如果数组未满，不需要清屏，而是用背景颜色重新覆盖之前的没用值，再接着绘制新的线段和值
    removeOldAndAddNewCurve();
  }
}

/**
 * @brief 绘制局部曲线
 * @param isFullPoints 数组是否满点
 */
void drawLocalCurve(bool isFullPoints) {
  if (isFullPoints) {
    // 如果数组已满，清除表格内所有内容并绘制
    clearTableAndDrawAllCurve();
  } else {
    // 如果数组未满，不需要清屏，而是用背景颜色重新覆盖之前的没用值，再接着绘制新的线段和值
    removeOldAndAddNewCurve();
  }
}


/**
 * @brief 清屏
 */
void clearScreen() {
  tft.fillScreen(TFT_BLACK); // 清屏为黑色
}

/**
 * @brief 绘制曲线框架：表头、横纵坐标、表格
 */
void drawGraphFrame() {
  // 1. 绘制表头
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE);
  tft.setCursor(GRAPH_SENSOR_X, GRAPH_SENSOR_Y);
  tft.print(currentSensorConfig.sensorName); // 绘制传感器名称
  // 绘制横轴属性time
  tft.setCursor(GRAPH_TIME_X, GRAPH_TIME_Y);
  tft.print("T:s");

  // 2. 绘制采样间隔
  tft.setCursor(GRAPH_INTERVAL_X, GRAPH_INTERVAL_Y);
  tft.print("Int:");
  // 使用第一个通道的采样间隔作为显示参考
  if (sampleIntervalMs[0] >= 10000 - 0.00001) {
    tft.print(sampleIntervalMs[0] / 1000.0, 1);
  } else {
    tft.print(sampleIntervalMs[0] / 1000.0, 2); // 保留两位小数
  }
  tft.print("s");

  // 3. 绘制横纵坐标轴
  tft.drawLine(GRAPH_X, GRAPH_Y + GRAPH_HEIGHT, GRAPH_X + GRAPH_WIDTH + AXIS_OUT_LENGTH, GRAPH_Y + GRAPH_HEIGHT, TFT_WHITE); // X轴
  tft.drawLine(GRAPH_X, GRAPH_Y - AXIS_OUT_LENGTH, GRAPH_X, GRAPH_Y + GRAPH_HEIGHT, TFT_WHITE); // Y轴

  // 4. 绘制横坐标刻度 (时间轴)
  drawAllTicks();
}

/**
 * @brief 绘制所有坐标轴刻度线和标签
 */
void drawAllTicks() {
  drawXAxisTicks();
  drawYAxisTicks();
}

/**
 * @brief 绘制横纵坐标刻度线和刻度值
 */
void drawXAxisTicks() {
  tft.setTextColor(TFT_DARKGREY);
  float oneSampleIntervalLength = mapValue(1, 0, MAX_POINTS - 1, 0, GRAPH_WIDTH); // 每个采样点的长度
  for (int i = 0; i < X_AXIS_TICK_COUNT; i++) {
    // 计算横坐标位置：需要通过采样点间隔来计算（每隔10个采样点的距离绘制一条刻度线）
    int x = GRAPH_X + oneSampleIntervalLength * X_AXIS_TICK_SAMPLE_POINTS * i;

    float t = i * X_AXIS_TICK_SAMPLE_POINTS * sampleIntervalMs[0] / 1000.0; // 时间刻度值（秒）使用第一个通道的采样间隔
    t += firstEleTimeOffset[0]; // 加上第一个元素的时间偏移量

    // 文本偏移量，确保文本居中
    int xBias = getDigitalWidth(int(t)) / 2 - 1;
    
    tft.setCursor(x - xBias, GRAPH_Y + GRAPH_HEIGHT + 2);
    tft.print(int(t)); // 显示时间刻度值
    // 绘制横坐标刻度线
    if (i > 0) { // 第一个刻度线不需要绘制
      tft.drawLine(x, GRAPH_Y, x, GRAPH_Y + GRAPH_HEIGHT, TFT_DARKGREY); // 绘制纵向刻度线
    }
  }
}

/**
 * @brief 绘制纵坐标刻度线和刻度值
 */
void drawYAxisTicks() {
  tft.setTextColor(TFT_DARKGREY);
  for (int i = 0; i < Y_AXIS_TICK_COUNT; i++) {
    int x = GRAPH_X; // 设置纵坐标刻度值位置
    int y = GRAPH_Y + GRAPH_HEIGHT * (1 - 1.0 * i / (Y_AXIS_TICK_COUNT - 1)); // 计算纵坐标位置
    int xLabel = x - 4 * DIGITAL_WIDTH; // 设置刻度值位置，向左偏移4个数字宽度
    int yLabel = y; // 刻度值位置与刻度线位置相同
    if (i == 0) {
      yLabel -= DIGITAL_HEIGHT - 3; // 第一个刻度线需要向上延伸
    } else {
      yLabel -= DIGITAL_HEIGHT / 2; // 其他刻度线向上偏移半个数字高度
    }
    tft.setCursor(xLabel, yLabel); // 设置文本位置
    float value = mapValue(i, 0, Y_AXIS_TICK_COUNT - 1, currentSensorConfig.sensorInputMin, currentSensorConfig.sensorInputMax); // 映射到实际输入范围
    if (value >= 100) {
      tft.print(int(value)); // 如果值大于等于100，直接打印整数
    } else {
      tft.print(value, SENSOR_VALUE_DIGITS); // 否则打印一位小数
    }
    // 绘制纵坐标刻度线
    if (i > 0) { // 第一个刻度线不需要绘制
      tft.drawLine(GRAPH_X + 1, y, GRAPH_X + GRAPH_WIDTH, y, TFT_DARKGREY); // 绘制横向网格线
    }
  }
}

/**
 * @brief 绘制当前数组内所有元素，相邻两个元素绘制线段
 */
void drawAllCurves() {
  for (int channel = 0; channel < currentSensorConfig.sensorCnt; channel++) {
    if (currentPoints[channel] < 2) return; // 至少需要两个点才能绘制线段

    int prevX, prevY;
    float curSensorValue;

    // 绘制第一个点
    prevX = GRAPH_X;
    curSensorValue = getSensorValue(channel, 0);
    prevY = GRAPH_Y + GRAPH_HEIGHT - mapValue(curSensorValue, currentSensorConfig.sensorInputMin, currentSensorConfig.sensorInputMax, 0, GRAPH_HEIGHT);

    uint16_t color = RGB2BGR(curveColor[channel]); // 获取当前通道的曲线颜色

    for (int i = 1; i < currentPoints[channel]; i++) {
      int currentX = GRAPH_X + mapValue(i, 0, MAX_POINTS - 1, 0, GRAPH_WIDTH);
      curSensorValue = getSensorValue(channel, i);
      int currentY = GRAPH_Y + GRAPH_HEIGHT - mapValue(curSensorValue, currentSensorConfig.sensorInputMin, currentSensorConfig.sensorInputMax, 0, GRAPH_HEIGHT);

      tft.drawLine(prevX, prevY, currentX, currentY, color); // 绘制线段

      prevX = currentX;
      prevY = currentY;
    }
  }
}

/**
 * @brief 获取当前绘图模式下第indx个点的传感器值
 * @param index 点的索引
 * @return 传感器值
 */
float getSensorValue(int channel, int index) {
  // 根据当前绘图模式来找到第indx个点的值
  if (currentDrawingMode == FULL_CURVE_MODE) {
    // 直接返回数组下标值
    return sensorValues[channel][index];
  } else if (currentDrawingMode == LOCAL_CURVE_MODE) {
    // 由于是循环数组，取模运算确保索引在有效范围内
    // i.如果数组未满，直接返回对应索引的值
    if (currentPoints[channel] < MAX_POINTS) {
      return sensorValues[channel][index];
    }
    // ii.如果数组已满，返回当前点索引加上偏移量
    else {
      return sensorValues[channel][(currentPointIdx[channel] + index) % MAX_POINTS]; // 循环数组
    }
  }
}


/**
 * @brief 在刻度线位置的元素旁边绘制该元素值
 */
void drawValueLabels() {
  tft.setTextSize(1);
  tft.setTextColor(RGB2BGR(TFT_CYAN), TFT_BLACK); // 设置文本颜色和背景色

  // 每隔 X_AXIS_TICK_SAMPLE_POINTS 个点绘制一次值标签
  int step = X_AXIS_TICK_SAMPLE_POINTS;

  for (int channel = 0; channel < currentSensorConfig.sensorCnt; channel++) {
    // 仅当传感器数量为1时，才绘制刻度值标签，避免多条曲线时标签重叠
    if (currentSensorConfig.sensorCnt == 1) {
      for (int i = 0; i < currentPoints[channel]; i += step) {
        float sensorValue = getSensorValue(channel, i); // 获取当前点的传感器值

        int x = GRAPH_X + mapValue(i, 0, MAX_POINTS - 1, 0, GRAPH_WIDTH);
        int y = GRAPH_Y + GRAPH_HEIGHT - mapValue(sensorValue, currentSensorConfig.sensorInputMin, currentSensorConfig.sensorInputMax, 0, GRAPH_HEIGHT);

        // 1.着重当前点位置（用绿色像素点标记）
        tft.drawPixel(x, y, RGB2BGR(TFT_PURPLE));
        
        // 2.显示当前点的值
        // 避免文本超出屏幕边缘
        int textX = x;
        int textY = y;
        moveAndLimitXY(textX, textY);

        tft.setCursor(textX, textY);
        tft.setTextColor(RGB2BGR(TFT_CYAN), TFT_BLACK); // 设置文本颜色和背景色
        if (sensorValue >= 100) {
          tft.print(int(sensorValue)); // 如果值大于等于100，直接打印整数
        } else {
          tft.print(sensorValue, currentSensorConfig.sensorPrecision);
        }
        // tft.print(sensorValue, currentSensorConfig.sensorPrecision); // 显示指定精度小数
      }
    }

    // 总是显示最新的一个点的值
    if (currentPoints[channel] > 0) {
      int lastIndex = currentPoints[channel] - 1;
      float lastValue = getSensorValue(channel, lastIndex);
      int x = GRAPH_X + mapValue(lastIndex, 0, MAX_POINTS - 1, 0, GRAPH_WIDTH);
      int y = GRAPH_Y + GRAPH_HEIGHT - mapValue(lastValue, currentSensorConfig.sensorInputMin, currentSensorConfig.sensorInputMax, 0, GRAPH_HEIGHT);

      // 调整位置避免覆盖
      int textX = x;
      int textY = y;
      moveAndLimitXY(textX, textY);

      tft.setCursor(textX, textY); // 放置在点附近
      tft.setTextColor(RGB2BGR(TFT_MAGENTA), TFT_BLACK); // 最新点用不同颜色
      // if (lastValue >= 100) {
      //   tft.print(int(lastValue)); // 如果值大于等于100，直接打印整数
      // } else {
      //   tft.print(lastValue, currentSensorConfig.sensorPrecision);
      // }
      tft.print(lastValue, currentSensorConfig.sensorPrecision); // 显示指定精度小数
    }
  }
}

/**
 * @brief 清除旧的内容，增加新的线段和值 (局部刷新)
 */
void removeOldAndAddNewCurve() {
  // 1.先找到上一个点的位置（因为这个函数只会在数组没满的时候调用，所以一定是顺序访问数组，不需要使用到循环）
  int lastPointIdx = currentPoints[0] - 2;
  if (lastPointIdx < 0) {
    return;
  }

  int x = GRAPH_X + mapValue(lastPointIdx, 0, MAX_POINTS - 1, 0, GRAPH_WIDTH);
  // y直接使用图标最上面，因为绘制了多条曲线，需要将y范围全部清除
  int y = GRAPH_Y;
  moveAndLimitXY(x, y);

  // 2.清除上一个点的显示的值（直接矩形填充到右边尽头和下面尽头）
  tft.fillRect(x, y, BOARD_WIDTH - x, GRAPH_Y + GRAPH_HEIGHT - y, RGB2BGR(TFT_BLACK));

  // 3.填充清除的内容（刻度线、刻度值、线段），增加新的线段
  //  i.遍历所有刻度线，如果有覆盖则重新绘制
  reDrawTicks(x, y, BOARD_WIDTH - x, GRAPH_Y + GRAPH_HEIGHT - y);

  //  ii.填充清除的线段 并 增加新的线段（因为值在最右边的时候不会超出边界，所以会遮挡住右边的线段）
  recoverAndAddNewCurve(lastPointIdx);

  //  iii.绘制标签（这里直接调用绘制所有标签，同时也能够绘制新的标签）
  drawValueLabels();
}

/**
 * @brief 重新绘制被覆盖的刻度线
 * @param sx, sy, w, h: 影响区域的左上角坐标和宽度、高度
 */
void reDrawTicks(int sx, int sy, int w, int h) {
  // 1.绘制横坐标刻度 (时间轴)
  tft.setTextColor(TFT_DARKGREY);
  float oneSampleIntervalLength = mapValue(1, 0, MAX_POINTS - 1, 0, GRAPH_WIDTH); // 每个采样点的长度
  for (int i = 1; i < X_AXIS_TICK_COUNT; i++) {
    // 计算横坐标位置：需要通过采样点间隔来计算（每隔10个采样点的距离绘制一条刻度线）
    int x = GRAPH_X + oneSampleIntervalLength * X_AXIS_TICK_SAMPLE_POINTS * i;
    if (x >= sx) {
      tft.drawLine(x, GRAPH_Y, x, GRAPH_Y + GRAPH_HEIGHT, TFT_DARKGREY); // 绘制纵向刻度线
    }
  }

  // 2.绘制纵坐标刻度 (值轴)
  for (int i = 1; i < Y_AXIS_TICK_COUNT; i++) {
    int y = GRAPH_Y + GRAPH_HEIGHT * (1 - 1.0 * i / (Y_AXIS_TICK_COUNT - 1)); // 计算纵坐标位置
    // 绘制纵坐标刻度线
    if (y >= sy && y <= sy + h) { 
      tft.drawLine(GRAPH_X + 1, y, GRAPH_X + GRAPH_WIDTH, y, TFT_DARKGREY); // 绘制横向网格线
    }
  }
}

/**
 * @brief 重新绘制所有曲线的从指定索引开始到当前最新的曲线线段
 * @param idx 上一个点的索引
 */
void recoverAndAddNewCurve(int idx) {
  if (idx < 0) return;

  for (int channel = 0; channel < currentSensorConfig.sensorCnt; channel++) {
    // 1.先找到上一个点的标签/值的位置
    int x = GRAPH_X + mapValue(idx, 0, MAX_POINTS - 1, 0, GRAPH_WIDTH);
    int y = GRAPH_Y + GRAPH_HEIGHT - mapValue(sensorValues[channel][idx], currentSensorConfig.sensorInputMin, currentSensorConfig.sensorInputMax, 0, GRAPH_HEIGHT);
    moveAndLimitXY(x, y);

    // 2.找到被遮挡的起始点的下标
    float oneSampleIntervalLength = mapValue(1, 0, MAX_POINTS - 1, 0, GRAPH_WIDTH); // 每个采样点的长度
    int startIdx = (x - GRAPH_X) / oneSampleIntervalLength; // 计算起始点的下标

    // 3.绘制从 startIdx 开始的线段
    int prevX = GRAPH_X + mapValue(startIdx, 0, MAX_POINTS - 1, 0, GRAPH_WIDTH);
    int prevY = GRAPH_Y + GRAPH_HEIGHT - mapValue(sensorValues[channel][startIdx], currentSensorConfig.sensorInputMin, currentSensorConfig.sensorInputMax, 0, GRAPH_HEIGHT);
    uint16_t color = RGB2BGR(curveColor[channel]); // 获取当前通道的曲线颜色
    for (int i = startIdx + 1; i < currentPoints[channel]; i++) {
      int currentX = GRAPH_X + mapValue(i, 0, MAX_POINTS - 1, 0, GRAPH_WIDTH);
      int currentY = GRAPH_Y + GRAPH_HEIGHT - mapValue(sensorValues[channel][i], currentSensorConfig.sensorInputMin, currentSensorConfig.sensorInputMax, 0, GRAPH_HEIGHT);

      tft.drawLine(prevX, prevY, currentX, currentY, color); // 绘制线段

      prevX = currentX;
      prevY = currentY;
    }
  }
}


/**
 * @brief 清除表格内容以及横轴刻度值，重新绘制
 */
void clearTableAndDrawAllCurve() {
  // 1.清除没用的内容
  //  i.清除表格内所有内容（表格内的曲线、刻度线、刻度线的传感器值）
  tft.fillRect(GRAPH_X + 1, GRAPH_Y - 1, BOARD_WIDTH - GRAPH_X - 1, GRAPH_HEIGHT + 1, RGB2BGR(TFT_BLACK)); // 用黑色填充整个图表区域

  //  ii.清除横轴刻度值（清除到横轴标签T:s之前）
  int startXTickValueX = GRAPH_X - getDigitalWidth(firstEleTimeOffset[0]) - 1;
  int startXTickValueY = GRAPH_Y + GRAPH_HEIGHT + 2;
  int clearXTickLength = GRAPH_TIME_X - startXTickValueX;
  tft.fillRect(startXTickValueX, startXTickValueY, clearXTickLength, DIGITAL_HEIGHT, RGB2BGR(TFT_BLACK));

  // 2.重新绘制清除的内容
  //  i.绘制坐标轴（当值=0时曲线会有点在x轴上，初始时间会有点在y轴上，移动的时候要去除）
  tft.drawLine(GRAPH_X, GRAPH_Y + GRAPH_HEIGHT, GRAPH_X + GRAPH_WIDTH + AXIS_OUT_LENGTH, GRAPH_Y + GRAPH_HEIGHT, TFT_WHITE); // X轴
  tft.drawLine(GRAPH_X, GRAPH_Y - AXIS_OUT_LENGTH, GRAPH_X, GRAPH_Y + GRAPH_HEIGHT, TFT_WHITE); // Y轴

  //  ii.绘制刻度线和刻度值
  drawAllTicks();
  
  //  iii.绘制所有曲线
  drawAllCurves();

  //  iv.绘制值标签
  drawValueLabels();
}


/**
 * @brief 更新屏幕显示的采样间隔
 */
void updateScreenInterval() {
  // 更新屏幕显示的采样间隔
  tft.fillRect(GRAPH_INTERVAL_X, GRAPH_INTERVAL_Y, BOARD_WIDTH - GRAPH_INTERVAL_X, DIGITAL_HEIGHT, RGB2BGR(TFT_BLACK)); // 清除旧的采样间隔文本
  
  tft.setTextColor(RGB2BGR(TFT_VIOLET), TFT_BLACK); 
  tft.setCursor(GRAPH_INTERVAL_X, GRAPH_INTERVAL_Y);
  tft.print("Int:");
  // 使用第一个通道的采样间隔作为显示参考
  if (sampleIntervalMs[0] >= 10000 - 0.00001) {
    tft.print(sampleIntervalMs[0] / 1000.0, 1);
  } else {
    tft.print(sampleIntervalMs[0] / 1000.0, 2); // 保留两位小数
  }
  tft.print("s");
}


/**
 * @brief 将 RGB565 格式的颜色转换为 BGR565 格式
 * @param color RGB565 格式的颜色
 * @return BGR565 格式的颜色
 */
uint16_t RGB2BGR(const uint16_t color) {
  // 将 RGB565 格式的颜色转换为 BGR565 格式
  uint16_t r = (color & 0xF800) >> 11; // 提取红色部分
  uint16_t g = (color & 0x07E0);       // 提取绿色部分
  uint16_t b = (color & 0x001F) << 11; // 提取蓝色部分并左移到正确位置
  return (b | g | r); // 合并为 BGR565 格式
}

/**
 * @brief 将 x 和 y 坐标移动到合适的位置（固定x+2、y+2），并限制在图表范围内
 * @param x 输入的 x 坐标
 * @param y 输入的 y 坐标
 */
void moveAndLimitXY(int &x, int &y) {
  // x位置避免超出屏幕右侧
  if (x + 5 * DIGITAL_WIDTH + 2 > BOARD_WIDTH) x = x - (x + 5 * DIGITAL_WIDTH + 2 - BOARD_WIDTH);
  x += 2; // 稍微偏移一下，避免遮挡曲线

  // y位置避免超出图表顶部和底部
  if (y < GRAPH_Y) y = GRAPH_Y;
  if (y + DIGITAL_HEIGHT + 2 > GRAPH_Y + GRAPH_HEIGHT) y = GRAPH_Y + GRAPH_HEIGHT - DIGITAL_HEIGHT - 2;
  y += 2; // 稍微偏移一下，避免遮挡曲线
}

/**
 * @brief 计算数字的宽度
 * @param value 数字值
 * @return 数字的宽度
 */
int getDigitalWidth(int value) {
  value = abs(value); // 取绝对值，避免负数影响宽度计算

  // 计算数字的宽度
  int width = 0;
  if (value == 0) {
    width = DIGITAL_WIDTH; // 数字0的宽度
  } else {
    while (value > 0) {
      value /= 10;
      width += DIGITAL_WIDTH; // 每个数字占用的宽度
    }
  }
  return width;
}

/**
 * @brief 更新模拟输入范围
 * @param amin 模拟输入的最小值
 * @param amax 模拟输入的最大值
 */
void updateAnalogInputRange(int amin, int amax) {
  // 更新模拟输入范围
  currentSensorConfig.analogInputMin = amin;
  currentSensorConfig.analogInputMax = amax;
}

/**
 * @brief 更新实际传感器输入范围
 * @param smin 实际传感器输入的最小值
 * @param smax 实际传感器输入的最大值
 */
void updateSensorInputRange(float smin, float smax) {
  // 更新实际输入范围
  currentSensorConfig.sensorInputMin = smin;
  currentSensorConfig.sensorInputMax = smax;
}