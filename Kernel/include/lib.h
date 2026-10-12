#ifndef LIB_H
#define LIB_H

#include <stdint.h>

void * memset(void * destination, int32_t character, uint64_t length);
void * memcpy(void * destination, const void * source, uint64_t length);

char *cpuVendor(char *result);

uint8_t inb(uint16_t port);
void outb(uint16_t port, uint8_t value);

uint64_t strLength(const char *str);
void strCopy(char *dest, const char *src, uint64_t maxLength);
int32_t strCompare(const char *s1, const char *s2);

uint32_t _xchg(volatile uint32_t *address, uint32_t value);

#endif