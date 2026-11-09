#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <lib.h>
#include <stdint.h>

#define KEYBOARD_DATA_PORT 0x60
#define BUFFER_SIZE 256
#define LEFT_SHIFT_SCAN 0x2A
#define RIGHT_SHIFT_SCAN 0x36
#define CTRL_SCAN 0x1D
#define C_SCAN 0x2E
#define D_SCAN 0x20
#define KEYBOARD_EOF_MARKER 0x04

void keyboardHandler(void);
char keyboardRead(void);
void keyboardHandlePendingKill(void);
void keyboardRemoveReader(int64_t pid);

#endif