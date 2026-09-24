#ifndef STDIO_H
#define STDIO_H

#include <stdint.h>
#include <syscalls.h>
#include <libString.h>

void printf(const char * str);
void putChar(char c);
char getChar();
int tryGetChar(char * c);
void clearScreen();
void backspace();
void printHex(uint64_t value);
void readLine(char * buffer, int maxLength);
void setCursorPosition(uint64_t column, uint64_t row);
void setCursorEnabled(uint8_t enabled);

#endif