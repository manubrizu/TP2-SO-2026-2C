#include <graphics.h>

void drawSprite(uint32_t x0, uint32_t y0, const uint8_t *sprite, uint32_t width, uint32_t height, const uint32_t *palette) {
    for (uint32_t y = 0; y < height; y++) {
        for (uint32_t x = 0; x < width; x++) {
            uint8_t value = sprite[y * width + x];

            if (value != 0) {
                putPixel(palette[value], x0 + x, y0 + y);
            }
        }
    }
}

void drawRect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t color) {
    for (uint32_t row = 0; row < height; row++) {
        for (uint32_t col = 0; col < width; col++) {
            putPixel(color, x + col, y + row);
        }
    }
}

void drawTextScaled(const char *text, uint32_t x, uint32_t y, uint32_t foregroundColor,uint32_t scale) {
    uint32_t cursorX = x;
    uint32_t cursorY = y;

    for (uint32_t i = 0; text[i] != 0; i++) {
        char c = text[i];

        if (c == '\n') {
            cursorX = x;
            cursorY += 16 * scale;
        } else {
            drawCharScaled(c, cursorX, cursorY, foregroundColor, scale);

            cursorX += 8 * scale;
        }
    }
}