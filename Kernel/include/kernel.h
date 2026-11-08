#ifndef KERNEL_H
#define KERNEL_H

#include <idtLoader.h>
#include <lib.h>
#include <moduleLoader.h>
#include <naiveConsole.h>
#include <stdint.h>
#include <string.h>
#include <terminal.h>
#include <time.h>

void *initializeKernelBinary(void);
int main(void);

#endif
