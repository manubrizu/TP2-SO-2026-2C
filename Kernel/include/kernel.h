#ifndef KERNEL_H
#define KERNEL_H

#include <stdint.h>
#include <string.h>
#include <lib.h>
#include <moduleLoader.h>
#include <naiveConsole.h>
#include <terminal.h>
#include <idtLoader.h>
#include <time.h>

void * initializeKernelBinary(void);
int main(void);

#endif 
