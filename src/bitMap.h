#ifndef BITMAP_H
#define BITMAP_H

#include <TFT_eSPI.h> 

#define CHAR_WIDTH 32 * 4 // 定义总字符的宽度
#define CHAR_HEIGHT 32    // 定义字符的高度

extern const unsigned char bitmap_bytes[]; // 位图数据
extern const uint16_t gImage_128x128[]; // 128x128的位图数据

// 这里是你的位图数据和相关函数的声明
void convertBitmapToPixels(const unsigned char* bitmap_data, uint16_t fg_color, uint16_t bg_color);
void drawChineseChar(int x, int y, const unsigned char* char_bitmap_data, uint16_t fg_color, uint16_t bg_color);

#endif