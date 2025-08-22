#include "draw_curve.h"
#include "config.h"
#include "data_handler.h"
#include "drawing.h"
#include "potentiometer.h"

unsigned long lastSampleTime = 0; // 上次采样的时间，这是一个全局状态，保留在这里

/**
 * @brief 初始化绘制曲线图
 */
void initDrawCurveGraph() {
  // 重置所有全局变量
  lastSampleTime = 0; // 重置上次采样时间
  for (int channel = 0; channel < MAX_CHANNELS; channel++) {
    currentPoints[channel] = 0; // 重置当前点数
    currentPointIdx[channel] = 0; // 重置当前点索引
    firstEleTimeOffset[channel] = 0; // 重置第一个元素的时间偏移量
    lastEleTimeOffset[channel] = 0; // 重置最后一个元素的时间偏移量
    sampleIntervalMs[channel] = SAMPLE_INTERVAL_MS; // 重置采样间隔
    for (int i = 0; i < MAX_POINTS; i++) {
      sensorValues[channel][i] = 0; // 重置传感器值
    }
  }

  tft.setTextSize(1); // 设置文本大小

  if (currentDrawingMode == LOCAL_CURVE_MODE) {
    // 获取电位器的值作为采样间隔，应用到所有通道
    unsigned long newSampleInterval = getSampleInterval();
    for (int channel = 0; channel < MAX_CHANNELS; channel++) {
      sampleIntervalMs[channel] = newSampleInterval;
    }
  }

  clearScreen(); // 清屏
  drawGraphFrame(); // 绘制初始框架
}

/**
 * @brief 采样点并绘制曲线
 */
void sampleAndDrawCurves() {
  changeSampleInterval(); // 检查电位器值并更新采样间隔
  samplePointAndDrawing(); // 采样点并绘制图形
}


/**
 * @brief 检查电位器值并更新采样间隔
 */
void changeSampleInterval() {
  if (currentDrawingMode == LOCAL_CURVE_MODE) {
    // 1. 检查电位器值并更新采样间隔
    unsigned long oldSampleIntervalMs = sampleIntervalMs[0]; // 保存旧的采样间隔（使用第一个通道作为参考）
    unsigned long newSampleInterval = getSampleInterval(); // 获取新的采样间隔
    if (oldSampleIntervalMs != newSampleInterval) {
      // 应用到所有通道
      for (int channel = 0; channel < MAX_CHANNELS; channel++) {
        sampleIntervalMs[channel] = newSampleInterval;
      }

      // 2.更新数组里面点的数量
      updateIntervalInArray(oldSampleIntervalMs, newSampleInterval);

      // 3.更新图表内容（包括间隔标签、曲线、横轴刻度值）
      updateScreenInterval(); // 更新屏幕显示的采样间隔
      clearTableAndDrawAllCurve(); // 清除表格内容并重新绘制所有曲线
    }
  }
}


/**
 * @brief 定时采样点并绘制曲线
 */
void samplePointAndDrawing() {
  unsigned long currentTime = millis();

  // 定时采样（使用第一个通道的采样间隔作为参考）
  if (currentTime - lastSampleTime >= sampleIntervalMs[0]) {
    lastSampleTime = currentTime;

    // --- 模拟传感器输入 (用一个模拟数组来代替真实A0读取) ---
    // 你可以在这里替换为 float sensorValue = analogRead(A0);
    // 这里我们使用一个简单的正弦波模拟数据，模拟值在 0 到 1023 之间
    float simulatedValue = 512.0 + 512.0 * sin((float)currentTime / 2000.0);
    float simulatedValue2 = 512.0 + 512.0 * cos((float)currentTime / 2000.0);

    // 真实使用的是用使用下面的代码来读取传感器值
    // float simulatedValue = analogRead(sensorPin); // 读取传感器引脚

    // 映射到实际输入范围
    simulatedValue = mapValue(simulatedValue, analogInputMin, analogInputMax, sensorInputMin, sensorInputMax);
    simulatedValue2 = mapValue(simulatedValue2, analogInputMin, analogInputMax, sensorInputMin, sensorInputMax);

    // --- 添加传感器值到数组 ---
    bool isNotFull;
    if (currentDrawingMode == FULL_CURVE_MODE) {
      // 所有曲线的isNotFull都是一样的，所以保留一个即可
      isNotFull = addSensorValueFullCurve(0, simulatedValue);
      addSensorValueFullCurve(1, simulatedValue2); // 添加第二个模拟值
    } else if (currentDrawingMode == LOCAL_CURVE_MODE) {
      isNotFull = addSensorValueLocalCurve(0, simulatedValue);
      addSensorValueLocalCurve(1, simulatedValue2); // 添加第二个模拟值
    }

    // 绘制更新
    renderGraph(!isNotFull);
  }
}
