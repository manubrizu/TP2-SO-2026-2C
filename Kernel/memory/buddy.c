// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include "MemoryManager.h"
#include "lib.h"
#include <stdint.h>

#define LEAF_SIZE 16 // tamaño minimo de bloque

// implementamos buddy con listas de bloques libres (doblemente enlazadas)
typedef struct List {
    struct List *next;
    struct List *prev;
} List;

// describe un tamaño de bloque 
typedef struct SizeInfo {
    List free; // header de la lista de bloques libres de ese tamaño
    unsigned char *alloc; // bitmap que indica qué bloques no están disponibles como bloques completos
    unsigned char *split; // bitmap que indica cuáles fueron divididos en dos bloques menores
} SizeInfo;

struct MemoryManagerCDT {
    unsigned char *base;
    SizeInfo *sizes;
    size_t count; // cuantos tamaños diferentes hay
    size_t virtualSize; // memoria en potencia de 2 para que pueda usar el buddy
    size_t capacity; // cantidad de memoria despues de alineación
    size_t total; // cantidad de memoria real recibida en managedSize
    size_t metadata; // bytes para sizeInfo, bitmaps,
    size_t overhead;
    size_t usedBlocks;
};

MemoryManagerADT createKernelMemoryManager(void *managedMemory, size_t managedSize){
    static struct MemoryManagerCDT control;
    return createMemoryManager(&control, managedMemory, managedSize);
}

static void listInit(List *head) {
    head->next = head;
    head->prev = head;
}

static int listEmpty(const List *head) {
    return head->next == head;
}

static void listRemove(List *node) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
}

// agrega un bloque libre al principio de la lista
static void listPush(List *head, void *address) {
    List *node = address;
    node->next = head->next;
    node->prev = head;
    head->next->prev = node;
    head->next = node;
}

static void *listPop(List *head) {
    List *node = head->next;
    listRemove(node);
    return node;
}

// order es cuantas veces duplicamos el tamaño minimo (LEAF_SIZE)
static size_t blockSize(size_t order) {
    return (size_t)LEAF_SIZE << order;
}

static size_t blockCount(MemoryManagerADT mm, size_t order) {
    return mm->virtualSize / blockSize(order);
}

// para ver si el bit que representa a un bloque (en un bitmap) está en 1 
// si en alloc está en 1 significa que no está disponible entero
// si en split está en 1 significa que fue dividido
// bits[0] guarda los bloques de 0 a 7, bits[1] de 8 a 15, etc
static int bitIsSet(const unsigned char *bits, size_t index) {
    unsigned char b = bits[index / 8];
    unsigned char m = (unsigned char)(1u << (index % 8));
    return (b & m) == m;
}

static void bitSet(unsigned char *bits, size_t index) {
    unsigned char b = bits[index / 8];
    unsigned char m = (unsigned char)(1u << (index % 8));
    bits[index / 8] = b | m;
}

static void bitClear(unsigned char *bits, size_t index) {
    unsigned char b = bits[index / 8];
    unsigned char m = (unsigned char)(1u << (index % 8));
    bits[index / 8] = b & ~m;
}

// recibe una dirección de memoria y calcula a qué bloque corresponde dentro del orden indicado
static size_t indexOf(MemoryManagerADT mm, size_t order, const void *p) {
    uintptr_t offset = (uintptr_t)p - (uintptr_t)mm->base;
    return offset / blockSize(order);
}

static void *blockAddress(MemoryManagerADT mm, size_t order, size_t index) {
    size_t offset = index * blockSize(order);
    return mm->base + offset;
}

// first y last son bytes (no indices)
static void markRange(MemoryManagerADT mm, size_t first, size_t last) {
    if (first == last) {
        return;
    }

    for (size_t order = 0; order < mm->count; order++) {
        size_t size = blockSize(order);
        size_t begin = first / size; // indice del primer bloque
        size_t finish = last / size;

        if (last % size != 0) { 
            finish++; // si termina en el medio de un bloque, redondeamos para arriba para marcar ese bloque como usado tambien
        }

        for (size_t index = begin; index < finish; index++) {
            bitSet(mm->sizes[order].alloc, index);

            if (order != 0) { // el orden 0 no tiene bitmap split porque los bloques no se dividen
                bitSet(mm->sizes[order].split, index);
            }
        }
    }
}

// un par de buddies son dos bloques del mismo tamaño que forman las mitades de un mismo bloque mas grande
static size_t addFreeBlockFromPair(MemoryManagerADT mm, size_t order, size_t index) {
    size_t buddy;

    if (index % 2 == 0) {
        buddy = index + 1;
    } else {
        buddy = index - 1;
    }

    size_t blocks = blockCount(mm, order);

    if (index >= blocks || buddy >= blocks) { 
        return 0;
    }

    int marked = bitIsSet(mm->sizes[order].alloc, index);
    int buddyMarked = bitIsSet(mm->sizes[order].alloc, buddy);

    if (marked == buddyMarked) { //si ambos estan libres tampoco los agrega a la lista porque se deben agregar como un solo bloque
        return 0;
    }

    size_t freeIndex;

    if (marked) {
        freeIndex = buddy;
    } else {
        freeIndex = index;
    }

    void *address = blockAddress(mm, order, freeIndex);
    listPush(&mm->sizes[order].free, address);
    return blockSize(order);
}

static int validateMemoryRegions(void *memoryForMemoryManager, void *managedMemory, size_t managedSize) {
    if (memoryForMemoryManager == NULL || managedMemory == NULL || managedSize < LEAF_SIZE || (uintptr_t)memoryForMemoryManager % sizeof(void *) != 0) {
        return 0;
    }

    uintptr_t memoryStart = (uintptr_t)managedMemory;
    uintptr_t managerStart = (uintptr_t)memoryForMemoryManager;
    size_t controlSize = sizeof(struct MemoryManagerCDT);

    if (managedSize > UINTPTR_MAX - memoryStart || controlSize > UINTPTR_MAX - managerStart) {
        return 0;
    }

    if (managerStart < memoryStart + managedSize && memoryStart < managerStart + controlSize) {
        return 0;
    }

    return 1;
}

static int initializeMemoryRegion(MemoryManagerADT mm, void *managedMemory, size_t managedSize) {
    uintptr_t memoryStart = (uintptr_t)managedMemory;
    size_t alignment = (LEAF_SIZE - memoryStart % LEAF_SIZE) % LEAF_SIZE;

    if (alignment >= managedSize) {
        return 0;
    }

    size_t capacity = (managedSize - alignment) & ~((size_t)LEAF_SIZE - 1);

    if (capacity < LEAF_SIZE) {
        return 0;
    }

    size_t count = 1;
    size_t virtualSize = LEAF_SIZE;

    while (virtualSize < capacity) {
        if (virtualSize > SIZE_MAX / 2) {
            return 0;
        }

        virtualSize *= 2;
        count++;
    }

    mm->base = (unsigned char *)(memoryStart + alignment);
    mm->capacity = capacity;
    mm->total = managedSize;
    mm->count = count;
    mm->virtualSize = virtualSize;
    mm->usedBlocks = 0;
    return 1;
}

static size_t calculateMetadataSize(MemoryManagerADT mm) {
    size_t metadata = mm->count * sizeof(SizeInfo); 

    for (size_t order = 0; order < mm->count; order++) {
        size_t blocks = blockCount(mm, order);
        size_t bytes = blocks / 8;

        if (blocks % 8 != 0) {
            bytes++;
        }

        size_t arrays = 1;

        if (order != 0) {
            arrays = 2;
        }

        if (bytes > (SIZE_MAX - metadata) / arrays) {
            return 0;
        }

        metadata += arrays * bytes;
    }

    if (metadata > SIZE_MAX - (LEAF_SIZE - 1)) {
        return 0;
    }

    metadata = (metadata + LEAF_SIZE - 1) & ~((size_t)LEAF_SIZE - 1); // redondea para arriba al siguiente multiplo de LEAF_SIZE

    return metadata;
}

static void initializeMetadata(MemoryManagerADT mm) {
    memset(mm->base, 0, mm->metadata); 
    mm->sizes = (SizeInfo *)mm->base;
    unsigned char *next = mm->base + mm->count * sizeof(SizeInfo);

    for (size_t order = 0; order < mm->count; order++) {
        size_t blocks = blockCount(mm, order);
        size_t bytes = blocks / 8;

        if (blocks % 8 != 0) {
            bytes++;
        }

        listInit(&mm->sizes[order].free);
        mm->sizes[order].alloc = next;
        next += bytes;

        if (order != 0) {
            mm->sizes[order].split = next;
            next += bytes;
        }
    }
}

static int initializeFreeLists(MemoryManagerADT mm) {
    markRange(mm, 0, mm->metadata); // marcar como no disponibles bytes para metadata
    markRange(mm, mm->capacity, mm->virtualSize);

    size_t freeBytes = 0;

    for (size_t order = 0; order + 1 < mm->count; order++) {
        size_t size = blockSize(order);
        size_t left = mm->metadata / size;

        if (mm->metadata % size != 0) {
            left++;
        }

        size_t right = mm->capacity / size;
        freeBytes += addFreeBlockFromPair(mm, order, left);

        if (right > left && right / 2 != left / 2) {
            freeBytes += addFreeBlockFromPair(mm, order, right);
        }
    }

    return freeBytes == mm->capacity - mm->metadata;
}

MemoryManagerADT createMemoryManager(void *restrict memoryForMemoryManager, void *restrict managedMemory, size_t managedSize) {
    if (!validateMemoryRegions(memoryForMemoryManager, managedMemory, managedSize)) {
        return NULL;
    }

    MemoryManagerADT mm = memoryForMemoryManager;

    if (!initializeMemoryRegion(mm, managedMemory, managedSize)) {
        return NULL;
    }

    mm->metadata = calculateMetadataSize(mm);

    if (mm->metadata == 0 || mm->metadata >= mm->capacity) {
        return NULL;
    }

    mm->overhead = mm->metadata + mm->total - mm->capacity;
    initializeMetadata(mm);

    if (!initializeFreeLists(mm)) {
        return NULL;
    }

    return mm;
}

static size_t findRequiredOrder(MemoryManagerADT mm, size_t bytes) {
    size_t order = 0;

    while (order < mm->count && blockSize(order) < bytes) {
        order++;
    }

    return order;
}

static size_t findFreeOrder(MemoryManagerADT mm, size_t requiredOrder) {
    size_t order = requiredOrder;
    while (order < mm->count && listEmpty(&mm->sizes[order].free)) {
        order++;
    }
    return order;
}

// divide un bloque hasta llegar al orden necesario y guarda mitades sobrantes en lista de bloques libres
static void splitBlock(MemoryManagerADT mm, unsigned char *block, size_t order, size_t requiredOrder) {
    while (order > requiredOrder) {
        bitSet(mm->sizes[order].split, indexOf(mm, order, block));
        order--;
        bitSet(mm->sizes[order].alloc, indexOf(mm, order, block));
        unsigned char *buddyAddress = block + blockSize(order);
        listPush(&mm->sizes[order].free, buddyAddress);
    }
}

// TODO: le falta protección de concurrencia
void *allocMemory(MemoryManagerADT restrict mm, size_t memoryToAllocate) {
    if (mm == NULL || memoryToAllocate == 0 || memoryToAllocate > mm->capacity) {
        return NULL;
    }

    size_t requiredOrder = findRequiredOrder(mm, memoryToAllocate);
    if (requiredOrder == mm->count) {
        return NULL;
    }
    size_t freeOrder = findFreeOrder(mm, requiredOrder);

    if (freeOrder == mm->count) {
        return NULL;
    }
    unsigned char *block = listPop(&mm->sizes[freeOrder].free);
    bitSet(mm->sizes[freeOrder].alloc, indexOf(mm, freeOrder, block));
    splitBlock(mm, block, freeOrder, requiredOrder);
    mm->usedBlocks++;
    return block;
}

// devuelve de que orden es el bloque que comienza en la direccion block
// utiliza que un bloque entregado entero no fue dividido pero su padre si
static size_t findAllocatedOrder(MemoryManagerADT mm, const void *block) {
    for (size_t order = 0; order + 1 < mm->count; order++) {
        size_t parentOrder = order + 1; 
        size_t parentIndex = indexOf(mm, parentOrder, block);
        if (bitIsSet(mm->sizes[parentOrder].split, parentIndex)) {
            return order;
        }
    }
    return mm->count - 1;
}

// TODO: le falta protección de concurrencia
void freeMemory(MemoryManagerADT mm, void *ptr) {
    if (mm == NULL || ptr == NULL) {
        return;
    }
    uintptr_t address = (uintptr_t)ptr;
    uintptr_t base = (uintptr_t)mm->base;
    if (address < base + mm->metadata || address >= base + mm->capacity) {
        return;
    }
    uintptr_t offset = address - base;
    if (offset % LEAF_SIZE != 0) { // direccion no alineada
        return;
    }
    unsigned char *block = ptr;
    size_t order = findAllocatedOrder(mm, block);
    size_t index = indexOf(mm, order, block);
    if (offset % blockSize(order) != 0 || mm->usedBlocks == 0 || !bitIsSet(mm->sizes[order].alloc, index)) { // que la direccion sea inicio de un bloque y haya asignación
        return;
    }
    while (order + 1 < mm->count) {
        index = indexOf(mm, order, block);
        size_t buddyIndex;
        if (index % 2 == 0) {
            buddyIndex = index + 1;
        } else {
            buddyIndex = index - 1;
        }
        bitClear(mm->sizes[order].alloc, index);
        if (bitIsSet(mm->sizes[order].alloc, buddyIndex)) {
            break;
        }
        // si el buddy estaba libre, los uno
        unsigned char *buddyAddress = blockAddress(mm, order, buddyIndex);
        listRemove((List *)buddyAddress);
        if (buddyIndex < index) {
            block = buddyAddress;
        }
        size_t parentOrder = order + 1;
        size_t parentIndex = indexOf(mm, parentOrder, block);
        bitClear(mm->sizes[parentOrder].split, parentIndex);
        order++;
    }
    index = indexOf(mm, order, block);
    bitClear(mm->sizes[order].alloc, index);
    listPush(&mm->sizes[order].free, block);
    mm->usedBlocks--;
}

// TODO: le falta protección de concurrencia
void memoryStatus(MemoryManagerADT mm, MemoryStatus *out) {
    if (out == NULL) {
        return;
    }
    memset(out, 0, sizeof(*out));
    if (mm == NULL) {
        return;
    }
    out->total = mm->total;
    out->overhead = mm->overhead;
    out->usedBlocks = mm->usedBlocks;
    for (size_t order = 0; order < mm->count; order++) {
        size_t size = blockSize(order);
        List *head = &mm->sizes[order].free;
        for (List *node = head->next; node != head; node = node->next) {
            out->free += size;
            out->freeBlocks++;
            if (size > out->largestFree) {
                out->largestFree = size;
            }
        }
    }
    out->used = out->total - out->overhead - out->free;
}