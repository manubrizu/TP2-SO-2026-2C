#include <stdio.h>

void printf(const char * str) {
    sys_write(1, str, strlen(str));
}

void putChar(char c) {
    sys_write(1, &c, 1);
}

char getChar() {
    char c;

    while (sys_read(0, &c, 1) == 0) {
    }

    return c;
}

int tryGetChar(char * c) {
    return sys_read(0, c, 1);
}

void clearScreen() {
    sys_clear_screen();
}

void backspace() {
    sys_backspace();
}

void printHex(uint64_t value){
    char* hex = "0123456789ABCDEF";

    printf("0x");
    
    for (int i = 60; i >= 0; i -= 4) {
        uint8_t digit = (value >> i) & 0xF;
        putChar(hex[digit]);
    }
}

void readLine(char * buffer, int maxLength) {
    int index = 0;

    while (1) {
        char c = getChar();

        if (c == '\n' || c == '\r') {
            putChar('\n');
            buffer[index] = 0;
            return;
        }

        if (c == '\b') {
            if (index > 0) {
                index--;
                backspace();
            }

            continue;
        }

        if (index < maxLength - 1) {
            buffer[index++] = c;
            putChar(c);
        }
    }
}

void setCursorPosition(uint64_t column, uint64_t row) {
    sys_set_cursor_position(column, row);
}

void setCursorEnabled(uint8_t enabled) {
    sys_set_cursor_enabled(enabled);
}