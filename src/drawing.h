#ifndef DRAWING_H
#define DRAWING_H

#include <TFT_eSPI.h> // 包含 TFT_eSPI 库
#include "config.h"   // 包含配置

// 声明TFT_eSPI对象，在drawing.cpp中定义
extern TFT_eSPI tft;

// --- 传感器配置结构体 ---
struct SensorConfig {
  const char* sensorName;        // 传感器名称
  int analogInputMin;            // 模拟输入最小值
  int analogInputMax;            // 模拟输入最大值
  float sensorInputMin;          // 传感器输入最小值  
  float sensorInputMax;          // 传感器输入最大值
  int sensorCnt;                 // 使用的引脚数量
  unsigned int sensorPin[MAX_CHANNELS]; // 传感器引脚数组
  unsigned int sensorPrecision;  // 传感器精度
};

// --- 当前传感器配置 ---
extern SensorConfig currentSensorConfig; 

// --- 设置当前绘制的传感器信息 ---
void setSensorInfo(const char* name, float inputMin, float inputMax, float sensorMin, float sensorMax, int sensorCnt, unsigned int pins[], unsigned int precision);

// --- Main Drawing Function ---
void renderGraph(bool isFullPoints); // 根据当前绘图模式绘制曲线

// --- Curve-Specific Drawing Functions ---
void drawFullCurve(bool isFullPoints);   // 绘制完整曲线
void drawLocalCurve(bool isFullPoints);  // 绘制局部曲线


// --- 通用绘制函数 ---
void clearScreen();
void drawGraphFrame();

void drawAllTicks();
void drawXAxisTicks();  // 绘制横轴刻度和值
void drawYAxisTicks();  // 绘制纵轴刻度和值

void drawAllCurves();
float getSensorValue(int channel, int index); // 获取当前绘图模式下第index个点的传感器值

void drawValueLabels(); // 绘制值标签（每隔一定点数绘制一次）

// 更新曲线绘制
//  完整曲线相关
void removeOldAndAddNewCurve();
void reDrawTicks(int sx, int sy, int w, int h);
void recoverAndAddNewCurve(int idx);
//  局部曲线相关
void clearTableAndDrawAllCurve();
void updateScreenInterval(); 


// 辅助函数
uint16_t RGB2BGR(const uint16_t color);
void moveAndLimitXY(int &x, int &y);
int getDigitalWidth(int value);
// 更新输入范围 和 实际数据范围，便于绘制不同的图
void updateAnalogInputRange(int amin, int amax);
void updateSensorInputRange(float smin, float smax);

#endif 