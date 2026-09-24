#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdint.h>
#include <registers.h>
#include <lib.h>

#define KEYBOARD_DATA_PORT 0x60
#define BUFFER_SIZE 256
#define LEFT_SHIFT_SCAN  0x2A
#define RIGHT_SHIFT_SCAN 0x36
#define F1_SCAN_CODE 0x3B

void keyboardHandler(void);
uint8_t keyboardHasData(void);
char keyboardGetChar(void);
char keyboardReadChar(void);
void saveKeyboardSnapshot(void);

#endif