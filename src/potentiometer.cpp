#include "potentiometer.h"

/**
 * @brief 根据电位器的模拟值计算其所属的分段。
 * 将0-1023的范围平均分成POTENTIOMETER_SEGMENTS个区间。
 * @return 所在的片段索引 (0 到 POTENTIOMETER_SEGMENTS-1)。
 */
int getSampleInterval() {
  int potValue = analogRead(POTENTIOMETER_PIN); // 读取电位器的模拟值 (0-1023)

  // 计算每个分段的宽度
  // 例如，如果总范围是1024 (0-1023)，分段数为10，则每个分段为102个单位
  int segmentWidth = 1024 / POTENTIOMETER_SEGMENTS;

  // 根据当前值计算所属的分段索引。
  // 例如，如果 potValue 是 150，segmentWidth 是 102，则 150 / 102 = 1
  int segmentIndex = potValue / segmentWidth;

  // 确保索引不会超出数组范围
  // 例如，如果 segmentWidth = 102，1023 / 102 = 10，需要限制最大索引为 POTENTIOMETER_SEGMENTS - 1
  if (segmentIndex >= POTENTIOMETER_SEGMENTS) {
    segmentIndex = POTENTIOMETER_SEGMENTS - 1;
  }

  // 确保索引不会是负数 (虽然 analogRead 不会返回负数)
  if (segmentIndex < 0) {
      segmentIndex = 0;
  }

  return SAMPLE_INTERVALS_MS[segmentIndex]; // 返回对应分段的采样间隔
}