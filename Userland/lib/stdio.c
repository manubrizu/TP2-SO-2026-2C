// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <stdio.h>
#include <stdint.h>
#include <stdarg.h>  

static int printUnsigned(uint64_t v, int base) {
    char buf[20];
    int n = 0, count;
    do { buf[n++] = "0123456789abcdef"[v % base]; v /= base; } while (v);
    count = n;
    while (n) putChar(buf[--n]);
    return count;
}

int printf(const char *fmt, ...) {
    va_list ap;
    int count = 0;
    va_start(ap, fmt);
    for (; *fmt; fmt++) {
        if (*fmt != '%') { putChar(*fmt); count++; continue; }
        fmt++;
        if (*fmt == 'l') fmt++;                      
        switch (*fmt) {
            case 'd': { int64_t v = va_arg(ap, int);   
                        if (v < 0) { putChar('-'); count++; v = -v; }
                        count += printUnsigned(v, 10); break; }
            case 'u': count += printUnsigned(va_arg(ap, unsigned), 10); break;
            case 'x': count += printUnsigned(va_arg(ap, unsigned), 16); break;
            case 'c': putChar(va_arg(ap, int)); count++; break;
            case 's': { const char *s = va_arg(ap, const char *);
                        while (*s) { putChar(*s++); count++; } break; }
            case '%': putChar('%'); count++; break;
        }
    }
    va_end(ap);
    return count;
}


void putChar(char c) {
    sys_write(1, &c, 1);
}

int getChar() {
    char c;

    if(sys_read(0, &c, 1) <= 0){
        return EOF;
    }

    return (unsigned char) c;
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

        if (c == EOF || c == '\n' || c == '\r') {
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