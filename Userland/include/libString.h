#ifndef LIBSTRING_H
#define LIBSTRING_H

#include <stdint.h>

uint64_t strlen(const char * str);
int strcmp(const char * a, const char * b);
uint64_t hexToUint64(const char *str);
void intToStr(uint64_t num, char *str);
int absInt(int x);

// Devuelve 1 si str es un entero sin signo válido y lo guarda en out. Si no, 0
int parseUint(const char *str, uint64_t *out);

#endif