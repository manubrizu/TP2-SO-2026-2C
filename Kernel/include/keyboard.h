#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdint.h>
#include <lib.h>

#define KEYBOARD_DATA_PORT 0x60
#define BUFFER_SIZE 256
#define LEFT_SHIFT_SCAN  0x2A
#define RIGHT_SHIFT_SCAN 0x36

void keyboardHandler(void);
char keyboardRead(void);

#endif