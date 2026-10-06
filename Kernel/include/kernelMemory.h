#ifndef KERNEL_MEMORY_H
#define KERNEL_MEMORY_H

#include <MemoryManager.h>

/*
 * Mapa de memoria del sistema:
 *   0x100000  kernel
 *   0x400000  modulo de codigo de userland
 *   0x500000  modulo de datos de userland
 *   0x600000  estructuras internas del memory manager
 *   0x700000  heap administrado (64 MB)
 */

#define MM_STRUCT_ADDRESS ((void *) 0x600000)
#define HEAP_START        ((void *) 0x700000)
#define HEAP_SIZE         (64 * 1024 * 1024)

extern MemoryManagerADT kernelMemoryManager;

#endif