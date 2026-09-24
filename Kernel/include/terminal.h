#ifndef TERMINAL_H
#define TERMINAL_H

#include <stdint.h>
#include <videoDriver.h>

#define SCREEN_WIDTH 1024
#define SCREEN_HEIGHT 768
#define TERMINAL_MARGIN_X 10
#define TERMINAL_MARGIN_Y 8
#define LINE_SPACING 6
#define PROMPT "user@kernel:~$ "

void terminalInit();
void terminalClear();
void terminalPutChar(char c);
void terminalWrite(const char * str);
void terminalLockPrompt();
void terminalUnlockPrompt();
void terminalSetScale(uint64_t scale);
void terminalDrawCursor();
void terminalEraseCursor();
void terminalToggleCursor();
void terminalSetCursorEnabled(uint8_t enabled);
void terminalBackspace();
void terminalSetCursorPosition(uint64_t column, uint64_t row);

#endif