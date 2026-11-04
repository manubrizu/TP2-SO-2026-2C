// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <videoDriver.h>

struct vbe_mode_info_structure {
    uint16_t attributes;
    uint8_t window_a;
    uint8_t window_b;
    uint16_t granularity;
    uint16_t window_size;
    uint16_t segment_a;
    uint16_t segment_b;
    uint32_t win_func_ptr;
    uint16_t pitch;
    uint16_t width;
    uint16_t height;
    uint8_t w_char;
    uint8_t y_char;
    uint8_t planes;
    uint8_t bpp;
    uint8_t banks;
    uint8_t memory_model;
    uint8_t bank_size;
    uint8_t image_pages;
    uint8_t reserved0;

    uint8_t red_mask;
    uint8_t red_position;
    uint8_t green_mask;
    uint8_t green_position;
    uint8_t blue_mask;
    uint8_t blue_position;
    uint8_t reserved_mask;
    uint8_t reserved_position;
    uint8_t direct_color_attributes;

    uint32_t framebuffer;
    uint32_t off_screen_mem_off;
    uint16_t off_screen_mem_size;
    uint8_t reserved1[206];
} __attribute__((packed));

typedef struct vbe_mode_info_structure * VBEInfoPtr;

VBEInfoPtr VBE_mode_info = (VBEInfoPtr) 0x0000000000005C00;

void putPixel(uint32_t hexColor, uint64_t x, uint64_t y) {
    uint8_t * framebuffer = (uint8_t *) (uint64_t) VBE_mode_info->framebuffer;

    uint64_t bytesPerPixel = VBE_mode_info->bpp / 8;
    uint64_t offset = x * bytesPerPixel + y * VBE_mode_info->pitch;

    framebuffer[offset]     = hexColor & 0xFF;          // B
    framebuffer[offset + 1] = (hexColor >> 8) & 0xFF;   // G
    framebuffer[offset + 2] = (hexColor >> 16) & 0xFF;  // R
}

void clearScreen(uint32_t color) {
    for (uint64_t y = 0; y < VBE_mode_info->height; y++) {
        for (uint64_t x = 0; x < VBE_mode_info->width; x++) {
            putPixel(color, x, y);
        }
    }
}

void drawRectangle(uint32_t color, uint64_t x, uint64_t y, uint64_t width, uint64_t height) {
    for (uint64_t row = 0; row < height; row++) {
        for (uint64_t col = 0; col < width; col++) {
            putPixel(color, x + col, y + row);
        }
    }
}

void drawCharScaled(char c, uint64_t x, uint64_t y, uint32_t color, uint64_t scale) {
    if((uint8_t) c >= 128) {
        return;
    }

    uint8_t * glyph = ATARI_FONT_8X8[(uint8_t)c];

    for (int row = 0; row < 8; row++) {
        uint8_t line = glyph[row];

        for (int col = 0; col < 8; col++) {
            if (line & (1 << (7 - col))) {
                for (uint64_t dy = 0; dy < scale; dy++) {
                    for (uint64_t dx = 0; dx < scale; dx++) {
                        putPixel(color, x + (7 - col) * scale + dx, y + row * scale + dy);
                    }
                }
            }
        }
    }
}

void drawStringScaled(const char * str, uint64_t x, uint64_t y, uint32_t color, uint64_t scale) {
    uint64_t currentX = x;
    uint64_t currentY = y;

    for (int i = 0; str[i] != 0; i++) {
        if (str[i] == '\n') {
            currentX = x;
            currentY += 8 * scale;
        } else {
            drawCharScaled(str[i], currentX, currentY, color, scale);
            currentX += 8 * scale;
        }
    }
}

void scrollUp(uint64_t npixels, uint32_t bg_color) {
    uint8_t * framebuffer = (uint8_t *) (uint64_t) VBE_mode_info->framebuffer;
    uint64_t pitch = VBE_mode_info->pitch;
    uint64_t height = VBE_mode_info->height;
    uint64_t width = VBE_mode_info->width;
    uint64_t bytesToShift = npixels * pitch;
    uint64_t totalBytes = height * pitch;

    for (uint64_t i = 0; i < totalBytes - bytesToShift; i++) {
        framebuffer[i] = framebuffer[i + bytesToShift];
    }

    for (uint64_t y = height - npixels; y < height; y++) {
        for (uint64_t x = 0; x < width; x++) {
            putPixel(bg_color, x, y);
        }
    }
}
