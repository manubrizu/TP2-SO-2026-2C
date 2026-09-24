#ifndef SYSCALLS_H
#define SYSCALLS_H

#include <stdint.h>

#define SYS_READ                0
#define SYS_WRITE               1
#define SYS_CLEAR_SCREEN        2
#define SYS_DRAW_RECT           3
#define SYS_SET_FONT_SIZE       4
#define SYS_GET_TIME            5
#define SYS_GET_REGS            6
#define SYS_BACKSPACE           7
#define SYS_DRAW_SPRITE         8
#define SYS_SET_CURSOR_POSITION 9
#define SYS_SET_CURSOR_ENABLED  10
#define SYS_DRAW_TEXT           11
#define SYS_PLAY_SOUND          12
#define SYS_STOP_SOUND          13  
#define SYS_DELAY_MS            14  
#define SYS_GET_MSEC            15
#define SYS_PLAY_MUSIC          16
#define SYS_SET_TARGET_HASH     17
#define SYS_GET_TARGET_HASH     18

 
uint64_t sys_read(uint64_t fd, char* buffer, uint64_t count);
uint64_t sys_write(uint64_t fd, const char* buffer, uint64_t count);

void sys_clear_screen();

void sys_set_font_size(uint64_t scale);

void sys_draw_rect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t color);

void sys_get_time(void* time);

uint64_t sys_get_regs(void * registers);

void sys_backspace();

void sys_set_cursor_position(uint64_t column, uint64_t row);

void sys_set_cursor_enabled(uint64_t enabled);

typedef struct {
    uint32_t x, y;
    const uint8_t  *sprite;
    uint32_t w, h;
    const uint32_t *palette;
} SpriteArgs;

void sys_draw_sprite(SpriteArgs *args);

typedef struct {
    const char * text;
    uint32_t x;
    uint32_t y;
    uint32_t color;
    uint32_t scale;
} TextArgs;

void sys_draw_text(TextArgs * args);

void sys_set_target_hash(uint64_t target);
uint64_t sys_get_target_hash(void);

void sys_play_sound(uint32_t nFreq, uint64_t duration);
void sys_stop_sound();
void sys_play_music(uint32_t nFreq);

void sys_delay_ms(uint64_t duration);

uint64_t sys_get_msec(void);

#endif