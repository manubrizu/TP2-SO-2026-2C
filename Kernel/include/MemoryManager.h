#ifndef MEMORY_MANAGER_H
#define MEMORY_MANAGER_H

#include <stddef.h>

typedef struct MemoryManagerCDT *MemoryManagerADT;

typedef struct MemoryStatus {
    size_t total;         
    size_t used;          
    size_t free;          
    size_t overhead;      
    size_t usedBlocks;
    size_t freeBlocks;
    size_t largestFree;   
} MemoryStatus;

MemoryManagerADT createMemoryManager(void *restrict memoryForMemoryManager, void *restrict managedMemory, size_t managedSize);

void *allocMemory(MemoryManagerADT restrict mm, size_t memoryToAllocate);

void freeMemory(MemoryManagerADT mm, void *ptr);

void memoryStatus(MemoryManagerADT mm, MemoryStatus *out);

MemoryManagerADT createKernelMemoryManager(void *managedMemory, size_t managedSize);

extern MemoryManagerADT kernelMemoryManager;

#endif