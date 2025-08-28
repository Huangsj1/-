#include "data_handler.h"
#include "config.h" // 包含宏定义
#include <TFT_eSPI.h> // 包含 TFT_eSPI 库
#include "drawing.h"

// 定义全局变量
float sensorValues[MAX_CHANNELS][MAX_POINTS]; // 存储传感器值的数组
int currentPoints[MAX_CHANNELS] = {0}; // 当前数组中已有的点数
int currentPointIdx[MAX_CHANNELS] = {0}; // 当前点的索引（用于局部曲线模式），使用循环数组

unsigned long sampleIntervalMs[MAX_CHANNELS] = {SAMPLE_INTERVAL_MS}; // 初始采样间隔（毫秒）
float firstEleTimeOffset[MAX_CHANNELS] = {0}; // 数组第一个元素的时间偏移量
float lastEleTimeOffset[MAX_CHANNELS] = {0};  // 最新采样点的时间偏移量

uint16_t curveColor[MAX_CHANNELS] = {TFT_YELLOW, TFT_GREEN}; // 曲线颜色数组

DrawingMode currentDrawingMode = FULL_CURVE_MODE; // 当前绘图模式

/**
 * @brief 将新的传感器值添加到数组中，如果数组未满则直接添加，
 * 如果数组已满则压缩数据并增加采样间隔。
 * @param channel 通道编号（第几条曲线）
 * @param value 待添加的传感器值
 * @return true 如果未满直接添加，false 如果数组已满则重构
 */
bool addSensorValueFullCurve(int channel, float value) {
  if (currentPoints[channel] != 0) {
    lastEleTimeOffset[channel] += sampleIntervalMs[channel] / 1000.0; // 更新时间偏移量
  }
  if (currentPoints[channel] < MAX_POINTS) {
    // 数组未满，直接添加
    sensorValues[channel][currentPoints[channel]++] = value;
    return true;
  } else {
    // 数组已满，需要压缩数据并增加采样间隔
    compressData(channel);
    // 压缩后，当前已有MAX_POINTS/2个点，下标currentPoints是MAX_POINTS/2，可以直接添加新值
    sensorValues[channel][currentPoints[channel]++] = value;
    return false;
  }
}

/**
 * @brief 压缩数据：将数组中的元素数量减半，并加倍采样间隔
 * @param channel 通道编号（第几条曲线）
 */
void compressData(int channel) {
  // 新数组只保留一半的元素，即隔一个点取一个
  int newCurrentPoints = 0;
  for (int i = 0; i < currentPoints[channel]; i += 2) {
    sensorValues[channel][newCurrentPoints++] = sensorValues[channel][i];
  }
  currentPoints[channel] = newCurrentPoints;

  sampleIntervalMs[channel] *= 2; // 采样间隔加倍
}


/**
 * @brief 将新的传感器值添加到数组中，使用局部曲线模式。
 * @param channel 通道编号（第几条曲线）
 * @param value 待添加的传感器值
 * @return true 数组未满直接在后面添加，false 数组已满通过循环数组来添加
 */
bool addSensorValueLocalCurve(int channel, float value) {
  if (currentPoints[channel] != 0) {
    lastEleTimeOffset[channel] += sampleIntervalMs[channel] / 1000.0; // 更新时间偏移量
  }
  if (currentPoints[channel] < MAX_POINTS) {
    // 数组未满，直接添加
    sensorValues[channel][currentPoints[channel]++] = value;
    currentPointIdx[channel] = (currentPointIdx[channel] + 1) % MAX_POINTS; // 更新当前点的索引
    return true;
  } else {
    // 数组已满，使用循环数组模式
    sensorValues[channel][currentPointIdx[channel]] = value; // 覆盖最旧的点
    currentPointIdx[channel] = (currentPointIdx[channel] + 1) % MAX_POINTS; // 更新当前点的索引
    // 更新第一个元素的时间
    firstEleTimeOffset[channel] += sampleIntervalMs[channel] / 1000.0;
    return false;
  }
}

/**
 * @brief 根据新的采样间隔来更新数组中的点，保留间隔中的点
 * @param oldInterval 旧的采样间隔
 * @param newInterval 新的采样间隔
 */
void updateIntervalInArray(unsigned long oldInterval, unsigned long newInterval) {
  // 1.如果时间间隔增大，数组点数量按照比例缩减
  if (newInterval > oldInterval) {
    int sampleIntervalRatio = newInterval / oldInterval; // 计算采样间隔的比例
    for (int channel = 0; channel < currentSensorConfig.sensorCnt; channel++) {
      int newPointCount = (currentPoints[channel] + sampleIntervalRatio - 1) / sampleIntervalRatio; // 计算新的点数量（向上取整）
      // 如果数组未满（顺序数组）
      if (currentPoints[channel] < MAX_POINTS) {
        // 更新数组元素
        for (int i = 0; i < newPointCount && i < currentPoints[channel]; i++) {
          sensorValues[channel][i] = sensorValues[channel][i * sampleIntervalRatio];
        }
      } else {
        // 数组元素已满（循环数组）
        int newArray[newPointCount]; // 创建一个新的数组来存储更新后的值
        for (int i = 0; i < newPointCount; i++) {
          // 计算新的索引位置
          int newIndex = (currentPointIdx[channel] + i * sampleIntervalRatio) % MAX_POINTS;
          newArray[i] = sensorValues[channel][newIndex]; // 将旧数组中的值复制到新数组
        }
        // 将新数组复制回原数组
        for (int i = 0; i < newPointCount; i++) {
          sensorValues[channel][i] = newArray[i];
        }
      }
      // 更新数组元素数量 和 索引
      currentPoints[channel] = newPointCount;
      currentPointIdx[channel] = newPointCount;
    }
    
  } else {
    for (int channel = 0; channel < currentSensorConfig.sensorCnt; channel++) {
      // 2.如果时间间隔减小，只保留最后一个点
      sensorValues[channel][0] = sensorValues[channel][(currentPointIdx[channel] - 1 + MAX_POINTS) % MAX_POINTS]; // 保留最后一个点
      currentPoints[channel] = 1; // 重置点数为1
      currentPointIdx[channel] = 1; // 重置当前点索引
      // 更新第一个点的时间偏移量：保持第一个点的时间偏移量与最新点一致
      firstEleTimeOffset[channel] = lastEleTimeOffset[channel];
    }
  }
}

/**
 * @brief 设置当前绘图模式
 * @param mode 要设置的绘图模式
 */
void setDrawingMode(DrawingMode mode) {
    currentDrawingMode = mode; // 设置当前绘图模式
}


/**
 * @brief 将一个值从一个范围映射到另一个范围
 */
float mapValue(float value, float inMin, float inMax, float outMin, float outMax) {
  value = value < inMin ? inMin : (value > inMax ? inMax : value); // 限制值在输入范围内
  // 防止除以零
  if (inMax == inMin) return outMin;
  return (value - inMin) * (outMax - outMin) / (inMax - inMin) + outMin;
}