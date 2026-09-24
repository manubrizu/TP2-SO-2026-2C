#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <stdint.h>
#include <videoDriver.h>

void drawSprite(uint32_t x0, uint32_t y0, const uint8_t *sprite, uint32_t width, uint32_t height, const uint32_t *palette);

void drawRect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t color);

void drawTextScaled(const char *text, uint32_t x, uint32_t y, uint32_t foregroundColor,uint32_t scale);

void drawGhost(uint32_t x, uint32_t y, const uint32_t palette[4]);

void drawPacman(uint32_t x, uint32_t y);


void drawTextScaled(const char *text, uint32_t x, uint32_t y, uint32_t foregroundColor, uint32_t scale);

#endif