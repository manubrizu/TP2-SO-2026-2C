#include <MemoryManager.h>
#include <stdint.h>

#define ALIGNMENT 8
#define ALIGN_UP(x) (((x) + (ALIGNMENT - 1)) & ~((size_t) (ALIGNMENT - 1)))

typedef struct MemoryManagerCDT {
    uint8_t * managedMemory;
    size_t    managedSize;
    size_t    nextFree;
    size_t    usedBlocks;
} MemoryManagerCDT;

MemoryManagerADT createMemoryManager(void *restrict memoryForMemoryManager,
                                     void *restrict managedMemory,
                                     size_t managedSize) {
    MemoryManagerADT mm = (MemoryManagerADT) memoryForMemoryManager;

    mm->managedMemory = (uint8_t *) managedMemory;
    mm->managedSize   = managedSize;
    mm->nextFree      = 0;
    mm->usedBlocks    = 0;

    return mm;
}

MemoryManagerADT createKernelMemoryManager(void * managedMemory, size_t managedSize) {
    static MemoryManagerCDT control;
    return createMemoryManager(&control, managedMemory, managedSize);
}

void * allocMemory(MemoryManagerADT restrict mm, size_t memoryToAllocate) {
    if (mm == NULL || memoryToAllocate == 0) {
        return NULL;
    }

    size_t size = ALIGN_UP(memoryToAllocate);

    if (size > mm->managedSize - mm->nextFree) {
        return NULL;
    }

    void * ptr = mm->managedMemory + mm->nextFree;

    mm->nextFree += size;
    mm->usedBlocks++;

    return ptr;
}

void freeMemory(MemoryManagerADT mm, void * ptr) {
    /* heap_1: todavia no se libera. Se implementa en el proximo paso. */
    (void) mm;
    (void) ptr;
}

void memoryStatus(MemoryManagerADT mm, MemoryStatus * out) {
    if (mm == NULL || out == NULL) {
        return;
    }

    out->total       = mm->managedSize;
    out->used        = mm->nextFree;
    out->free        = mm->managedSize - mm->nextFree;
    out->overhead    = sizeof(MemoryManagerCDT);
    out->usedBlocks  = mm->usedBlocks;
    out->freeBlocks  = (mm->nextFree < mm->managedSize) ? 1 : 0;
    out->largestFree = mm->managedSize - mm->nextFree;
}