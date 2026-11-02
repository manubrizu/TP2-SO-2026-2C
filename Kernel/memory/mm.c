// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <MemoryManager.h>
#include <stdint.h>

/*
 * Free list ordenada por direccion, first fit, con coalescing al liberar.
 * Cada bloque (libre u ocupado) empieza con un BlockHeader.
 */

#define ALIGNMENT 16
#define ALIGN_UP(x) (((x) + (ALIGNMENT - 1)) & ~((size_t) (ALIGNMENT - 1)))

typedef struct BlockHeader {
    size_t size;                 // tamaño total del bloque, header incluido
    struct BlockHeader *next;    // libre: siguiente bloque libre. ocupado: ALLOCATED_MAGIC
} BlockHeader;

#define HEADER_SIZE     ALIGN_UP(sizeof(BlockHeader))
#define MIN_BLOCK_SIZE  (HEADER_SIZE + ALIGNMENT)   // no se parte si el resto no entra
#define ALLOCATED_MAGIC ((BlockHeader *) 0xA110C8EDA110C8EDULL)

typedef struct MemoryManagerCDT {
    uint8_t     *start;          // inicio alineado de la memoria administrada
    size_t       size;           // tamaño usable (multiplo de ALIGNMENT)
    BlockHeader *freeList;       // ordenada por direccion creciente
    size_t       usedBytes;      // suma de los bloques ocupados (con header)
    size_t       usedBlocks;     // cantidad de bloques ocupados (con header)
} MemoryManagerCDT;

MemoryManagerADT createMemoryManager(void *restrict memoryForMemoryManager,
                                     void *restrict managedMemory,
                                     size_t managedSize) {
    MemoryManagerADT mm = (MemoryManagerADT) memoryForMemoryManager;

    uintptr_t begin = ALIGN_UP((uintptr_t) managedMemory);
    uintptr_t end   = ((uintptr_t) managedMemory + managedSize) & ~((uintptr_t) (ALIGNMENT - 1));

    mm->start      = (uint8_t *) begin;
    mm->size       = (end > begin) ? (size_t) (end - begin) : 0;
    mm->usedBytes  = 0;
    mm->usedBlocks = 0;
    mm->freeList   = NULL;

    if (mm->size >= MIN_BLOCK_SIZE) {
        BlockHeader *first = (BlockHeader *) mm->start;
        first->size = mm->size;
        first->next = NULL;
        mm->freeList = first;
    } else {
        mm->size = 0;
    }

    return mm;
}

MemoryManagerADT createKernelMemoryManager(void *managedMemory, size_t managedSize) {
    static MemoryManagerCDT control;
    return createMemoryManager(&control, managedMemory, managedSize);
}

void *allocMemory(MemoryManagerADT restrict mm, size_t memoryToAllocate) {
    if (mm == NULL || memoryToAllocate == 0 || memoryToAllocate > mm->size) {
        return NULL;
    }

    size_t needed = ALIGN_UP(memoryToAllocate + HEADER_SIZE);
    if (needed > mm->size) {
        return NULL;
    }

    BlockHeader *prev = NULL;
    BlockHeader *curr = mm->freeList;

    while (curr != NULL && curr->size < needed) {   // first fit
        prev = curr;
        curr = curr->next;
    }
    if (curr == NULL) {
        return NULL;
    }

    if (curr->size - needed >= MIN_BLOCK_SIZE) {
        // partir: el resto queda como bloque libre en el mismo lugar de la lista
        BlockHeader *rest = (BlockHeader *) ((uint8_t *) curr + needed);
        rest->size = curr->size - needed;
        rest->next = curr->next;
        curr->size = needed;

        if (prev == NULL) mm->freeList = rest;
        else              prev->next   = rest;
    } else {
        // usar el bloque entero
        if (prev == NULL) mm->freeList = curr->next;
        else              prev->next   = curr->next;
    }

    curr->next = ALLOCATED_MAGIC;
    mm->usedBytes += curr->size;
    mm->usedBlocks++;

    return (uint8_t *) curr + HEADER_SIZE;
}

void freeMemory(MemoryManagerADT mm, void *ptr) {
    if (mm == NULL || ptr == NULL) {
        return;
    }

    uint8_t *p = (uint8_t *) ptr;
    if (p < mm->start + HEADER_SIZE || p >= mm->start + mm->size ||
        ((uintptr_t) p & (ALIGNMENT - 1)) != 0) {
        return;                                   // puntero ajeno al heap
    }

    BlockHeader *block = (BlockHeader *) (p - HEADER_SIZE);
    if (block->next != ALLOCATED_MAGIC) {
        return;                                   // double free o puntero invalido
    }

    mm->usedBytes -= block->size;
    mm->usedBlocks--;

    // buscar el lugar en la lista (ordenada por direccion)
    BlockHeader *prev = NULL;
    BlockHeader *curr = mm->freeList;
    while (curr != NULL && curr < block) {
        prev = curr;
        curr = curr->next;
    }

    // coalescing con el siguiente
    if (curr != NULL && (uint8_t *) block + block->size == (uint8_t *) curr) {
        block->size += curr->size;
        block->next  = curr->next;
    } else {
        block->next = curr;
    }

    // coalescing con el anterior
    if (prev != NULL && (uint8_t *) prev + prev->size == (uint8_t *) block) {
        prev->size += block->size;
        prev->next  = block->next;
    } else if (prev != NULL) {
        prev->next = block;
    } else {
        mm->freeList = block;
    }
}

void memoryStatus(MemoryManagerADT mm, MemoryStatus *out) {
    if (mm == NULL || out == NULL) {
        return;
    }

    size_t freeBytes = 0, freeBlocks = 0, largest = 0;
    for (BlockHeader *b = mm->freeList; b != NULL; b = b->next) {
        freeBytes += b->size;
        freeBlocks++;
        if (b->size > largest) largest = b->size;
    }

    out->total       = mm->size;
    out->used        = mm->usedBytes;
    out->free        = freeBytes;
    out->overhead    = sizeof(MemoryManagerCDT) + (mm->usedBlocks + freeBlocks) * HEADER_SIZE;
    out->usedBlocks  = mm->usedBlocks;
    out->freeBlocks  = freeBlocks;
    out->largestFree = (largest > HEADER_SIZE) ? largest - HEADER_SIZE : 0;   // payload maximo pedible
}