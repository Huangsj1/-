#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h> // 需要包含Arduino以便使用uint16_t等类型

// --- 屏幕/板子尺寸 (TFT_eSPI 在 User_Setup.h 中定义了 TFT_WIDTH 和 TFT_HEIGHT) ---
// 这里是根据 TFT_eSPI 库在横屏模式下的宽高重定义
#define BOARD_WIDTH (TFT_HEIGHT) // 假设屏幕旋转后横向宽度为物理高度
#define BOARD_HEIGHT (TFT_WIDTH) // 假设屏幕旋转后纵向高度为物理宽度

// --- 绘图区域定义 ---
// 起始点坐标
#define GRAPH_X 25
#define GRAPH_Y 20
// 注意：这里使用 BOARD_WIDTH 和 BOARD_HEIGHT
#define GRAPH_WIDTH (BOARD_WIDTH - GRAPH_X - 7)
#define GRAPH_HEIGHT (BOARD_HEIGHT - GRAPH_Y - 10)

// 坐标轴外延长度
#define AXIS_OUT_LENGTH 3 // 坐标轴外延长度

// 传感器标签位置（x、y坐标）
#define GRAPH_SENSOR_X 5
#define GRAPH_SENSOR_Y 3

// 时间间隔标签位置（x、y坐标）
#define GRAPH_INTERVAL_X (GRAPH_X + GRAPH_WIDTH - 8 * DIGITAL_WIDTH)
#define GRAPH_INTERVAL_Y 3

// 横轴时间标签位置（x、y坐标）
#define GRAPH_TIME_X (GRAPH_X + GRAPH_WIDTH - 2 * DIGITAL_WIDTH)
#define GRAPH_TIME_Y (GRAPH_Y + GRAPH_HEIGHT + 2)


// --- 曲线绘制配置 ---
#define MAX_CHANNELS  2   // 最多同时2条曲线
#define MAX_POINTS 40 // 曲线绘制的最大点数（数组大小）
#define SAMPLE_INTERVAL_MS 100 // 默认采样间隔（毫秒）


// 默认的输入范围
// --- 模拟输入范围（0～1023） ---
#define Y_SCALE_MAX 1023.0
#define Y_SCALE_MIN 0.0

// --- 实际输入值的范围（需要将模拟输入范围 映射到 实际输入范围） ---
// 例如：将模拟输入范围 0～1023 映射到 实际输入范围 0～14
#define Y_AXIS_MAX 14.0 // 实际输入值的最大值
#define Y_AXIS_MIN 0.0  // 实际输入值的最小值

#define DEFAULT_SENSOR_NAME "Sensor" // 默认传感器名称

#define DEFAULT_SENSOR_PIN A2 // 默认传感器引脚


// --- 坐标轴刻度数量 ---
// y轴固定为 5 个刻度
#define Y_AXIS_TICK_COUNT 5
// x轴根据采样点数量动态计算
#define X_AXIS_TICK_SAMPLE_POINTS 10 // 每隔多少个采样点绘制一个刻度
#define X_AXIS_TICK_COUNT (MAX_POINTS / X_AXIS_TICK_SAMPLE_POINTS) // 每隔一定采样点绘制一个刻度


// --- 字体定义 (确保在 User_Setup.h 中启用了 LOAD_GLCD 或其他字体) ---
#define DIGITAL_WIDTH 6  // 默认字体的宽度
#define DIGITAL_HEIGHT 8 // 默认字体的高度


// --- 传感器值输出格式 ---
// 这里假设传感器值是浮点数，保留一位小数
#define SENSOR_VALUE_DIGITS 1 // 小数位数


// --- Drawing Modes ---
enum DrawingMode {
  FULL_CURVE_MODE, // 全量曲线模式，绘制所有点
  LOCAL_CURVE_MODE // 局部曲线模式，满时移除最旧元素
};

extern DrawingMode currentDrawingMode;

// --- 初始采样间隔 ---
// extern unsigned long sampleIntervalMs; 


#endif // CONFIG_H