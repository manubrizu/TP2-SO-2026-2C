// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <terminal.h>

static uint64_t cursorX = TERMINAL_MARGIN_X;
static uint64_t cursorY = TERMINAL_MARGIN_Y;
static uint64_t minCursorX = TERMINAL_MARGIN_X;
static volatile uint8_t cursorVisible = 0;
static volatile uint8_t terminalUpdating = 0;
static volatile uint8_t cursorEnabled = 1;
static uint64_t scale = 2;
static uint32_t foregroundColor = 0x0000FF00;   
static uint32_t backgroundColor = 0x00000000;  

static uint64_t charWidth() {
    return 8 * scale;
}

static uint64_t charHeight() {
    return charWidth();
}

static uint64_t lineHeight() {
    return charHeight() + LINE_SPACING;
}

void terminalLockPrompt() {
    minCursorX = cursorX;
}

void terminalUnlockPrompt() {
    minCursorX = TERMINAL_MARGIN_X;
}

void terminalSetScale(uint64_t newScale) {
    if (newScale < 1 || newScale > 5) {
        return;
    }

    if (cursorVisible) {
        terminalEraseCursor();
    }

    scale = newScale;

    terminalClear();
    
    terminalUnlockPrompt();
    
    terminalDrawCursor();
}

void terminalClear() {
    terminalUpdating = 1;

    clearScreen(backgroundColor);

    cursorX = TERMINAL_MARGIN_X;
    cursorY = TERMINAL_MARGIN_Y;
    minCursorX = TERMINAL_MARGIN_X;

    cursorVisible = 0;

    terminalUpdating = 0;
}

void terminalInit() {
    terminalClear();
}

static void terminalNewline() {
    cursorX = TERMINAL_MARGIN_X;
    cursorY += lineHeight();

    if (cursorY + lineHeight() >= SCREEN_HEIGHT) {
        scrollUp(lineHeight(), backgroundColor);
        cursorY -= lineHeight();
    }
}

void terminalPutChar(char c) {
    terminalUpdating = 1;

    uint8_t wasVisible = cursorVisible;

    if (cursorVisible) {
        terminalEraseCursor();
    }

    if (c == '\n') {
        terminalNewline();
    } 
    else if (c == '\t') {
        for (int i = 0; i < 4; i++) {
            drawRectangle(backgroundColor, cursorX, cursorY, charWidth(), charHeight());

            drawCharScaled(' ', cursorX, cursorY, foregroundColor, scale);
            cursorX += charWidth();
        }
    } 
    else {         
         drawRectangle(backgroundColor, cursorX, cursorY, charWidth(), charHeight());

        drawCharScaled(c, cursorX, cursorY, foregroundColor, scale);

        cursorX += charWidth();

        if (cursorX + charWidth() >= SCREEN_WIDTH - TERMINAL_MARGIN_X) {
            terminalNewline();
        }
    }

    if (wasVisible) {
        terminalDrawCursor();
    }

    terminalUpdating = 0;
}

void terminalWrite(const char * str) {
    for (int i = 0; str[i] != 0; i++) {
        terminalPutChar(str[i]);
    }
}

void terminalDrawCursor() {
    if (!cursorEnabled || cursorVisible) {
        return;
    }
    
    drawRectangle(foregroundColor, cursorX, cursorY + charHeight() - 2, charWidth(), 2);
    cursorVisible = 1;
}

void terminalEraseCursor() {
    if (!cursorVisible) {
        return;
    }

    drawRectangle(backgroundColor, cursorX, cursorY + charHeight() - 2, charWidth(), 2);
    cursorVisible = 0;
}

void terminalToggleCursor() {
    if (!cursorEnabled || terminalUpdating) {
        return;
    }

    if (cursorVisible) {
        terminalEraseCursor();
    } else {
        terminalDrawCursor();
    }
}

void terminalSetCursorEnabled(uint8_t enabled) {
    terminalUpdating = 1;

    if (!enabled) {
        terminalEraseCursor();
        cursorEnabled = 0;
    } else {
        cursorEnabled = 1;
    }

    terminalUpdating = 0;
}

void terminalBackspace() {
    terminalUpdating = 1;

    uint8_t wasVisible = cursorVisible;

    if (cursorVisible) {
        terminalEraseCursor();
    }

    if (cursorX > minCursorX) {
        cursorX -= charWidth();
        drawRectangle(backgroundColor, cursorX, cursorY, charWidth(), charHeight());
    }

    if (wasVisible) {
        terminalDrawCursor();
    }

    terminalUpdating = 0;
}

void terminalSetCursorPosition(uint64_t column, uint64_t row) {
    terminalUpdating = 1;

    if (cursorVisible) {
        terminalEraseCursor();
    }

    cursorX = TERMINAL_MARGIN_X + column * charWidth();
    cursorY = TERMINAL_MARGIN_Y + row * lineHeight();

    terminalUpdating = 0;
}