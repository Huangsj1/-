#ifndef POTENTIOMETER_CONFIG_H
#define POTENTIOMETER_CONFIG_H

#include <Arduino.h>

// 定义电位器连接的模拟输入引脚
#define POTENTIOMETER_PIN A0 // 将电位器OUT引脚连接到Arduino的A0引脚

// --- 电位器配置 ---
// 动态采样间隔，供localCurve模式使用
// 采样数组，将电位器的0～1023的值分成多个段，每个段对应一个实际值
#define POTENTIOMETER_SEGMENTS 9 // 电位器分段数

// 将1000当作1，全部都是2的倍数
const int SAMPLE_INTERVALS_MS[POTENTIOMETER_SEGMENTS] = {
    125, 250, 500, 1000, 2000, 4000, 8000, 16000, 32000
};

// --- 函数声明 ---
int getSampleInterval();

#endif