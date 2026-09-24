#ifndef VIDEO_DRIVER_H
#define VIDEO_DRIVER_H

#include <stdint.h>
#include <font.h>

void putPixel(uint32_t hexColor, uint64_t x, uint64_t y);
void drawRectangle(uint32_t color, uint64_t x, uint64_t y, uint64_t width, uint64_t height);
void clearScreen(uint32_t color);
void drawCharScaled(char c, uint64_t x, uint64_t y, uint32_t color, uint64_t scale);
void drawStringScaled(const char * str, uint64_t x, uint64_t y, uint32_t color , uint64_t scale);
void scrollUp(uint64_t npixels, uint32_t bg_color);

#endif