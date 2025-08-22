#include <Arduino.h>
#include <TFT_eSPI.h> 
#include "drawing.h"
#include "firstScreen.h"
#include "button.h"
#include "buttonHandler.h"
#include "systemStateHandler.h"

extern TFT_eSPI tft; // 声明tft对象，它在drawing.cpp中定义

const int sensorLightPin = A2;   // 光敏传感器引脚
const int ledPin = 3;       // LED 引脚 (PWM)

// void setup() {
//   Serial.begin(9600);
//   Serial.println("系统启动...");

//   pinMode(ledPin,OUTPUT);
// }

// void loop() {
//   int sensorValue = analogRead(sensorLightPin); // 读取光敏传感器的模拟值

//   // 将传感器值映射到 PWM 范围 (0 ~ 255)
//   int ledValue = map(sensorValue, 0, 1023, 0, 255);
//   // 输出到 LED
//   analogWrite(ledPin, ledValue);

//   // 打印调试信息
//   Serial.print("Sensor: ");
//   Serial.print(sensorValue);
//   Serial.print(" -> LED: ");
//   Serial.println(ledValue);
//   delay(1000); // 延时1秒
// }

void setup() {
  Serial.begin(9600);
  Serial.println("系统启动...");

  // 初始化TFT屏幕
  tft.init();
  tft.setRotation(1); // 设置屏幕方向，根据你的实际屏幕来调整
  tft.fillScreen(TFT_BLACK); // 清屏为黑色

  // 初始页面设置
  setupFirstScreen();
}

void loop() {
  // 读取按钮值
  int buttonValue = readButton();
  handleButtonPress(buttonValue, handleButtonProcess); // 处理按钮按下事件

  // 处理系统状态
  handleSystemState();
}