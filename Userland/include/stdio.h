#ifndef STDIO_H
#define STDIO_H

#include <stdint.h>
#include <syscalls.h>
#include <stdarg.h>  
#include <stddef.h>
#include <libString.h>

#define EOF (-1)

int printf(const char *fmt, ...);
void putChar(char c);
int getChar(void);
int tryGetChar(char * c);
void clearScreen();
void backspace();
void printHex(uint64_t value);
void readLine(char * buffer, int maxLength);
void setCursorPosition(uint64_t column, uint64_t row);
void setCursorEnabled(uint8_t enabled);

#endif