#ifndef DATA_HANDLER_H
#define DATA_HANDLER_H

#include "config.h" // 包含配置

// --- 曲线绘制数据 ---
extern float sensorValues[MAX_CHANNELS][MAX_POINTS]; // 存储传感器值的数组
extern int currentPoints[MAX_CHANNELS]; // 当前数组中已有的点数
extern int currentPointIdx[MAX_CHANNELS]; // 当前点的索引（用于局部曲线模式）
extern unsigned long sampleIntervalMs[MAX_CHANNELS]; // 采样间隔
extern float firstEleTimeOffset[MAX_CHANNELS]; // 数组第一个元素的时间偏移量
extern float lastEleTimeOffset[MAX_CHANNELS]; // 时间偏移量（用于局部曲线模式）
extern uint16_t curveColor[MAX_CHANNELS]; // 曲线颜色数组

// for FULL_CURVE_MODE
bool addSensorValueFullCurve(int channel, float value);
void compressData(int channel);

// for LOCAL_CURVE_MODE
bool addSensorValueLocalCurve(int channel, float value);
void updateIntervalInArray(unsigned long oldInterval, unsigned long newInterval);

void setDrawingMode(DrawingMode mode);

// 功能函数
float mapValue(float value, float inMin, float inMax, float outMin, float outMax);

#endif