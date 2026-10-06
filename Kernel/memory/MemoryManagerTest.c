#include <MemoryManager.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define MM_BYTES   (1 << 20)
#define HEAP_BYTES (1 << 20)

static uint8_t mmRegion[MM_BYTES];
static uint8_t heapRegion[HEAP_BYTES];

static void printStatus(MemoryManagerADT mm, const char * label) {
    MemoryStatus st;
    memoryStatus(mm, &st);

    printf("%-18s total=%zu used=%zu free=%zu bloques=%zu/%zu mayorLibre=%zu\n",
           label, st.total, st.used, st.free,
           st.usedBlocks, st.freeBlocks, st.largestFree);
}

int main(void) {
    MemoryManagerADT mm = createMemoryManager(mmRegion, heapRegion, HEAP_BYTES);

    printStatus(mm, "inicial");

    void * a = allocMemory(mm, 100);
    void * b = allocMemory(mm, 4000);
    void * c = allocMemory(mm, 32);

    printf("a=%p b=%p c=%p\n", a, b, c);
    printStatus(mm, "tres reservas");

    memset(a, 0xAA, 100);
    memset(b, 0xBB, 4000);
    memset(c, 0xCC, 32);

    for (int i = 0; i < 100; i++) {
        if (((uint8_t *) a)[i] != 0xAA) {
            printf("ERROR: a pisado en %d\n", i);
            return 1;
        }
    }

    freeMemory(mm, b);
    printStatus(mm, "libere b");

    void * d = allocMemory(mm, 4000);
    printf("d=%p  (deberia reusar el hueco de b: %s)\n",
           d, d == b ? "si" : "no");

    freeMemory(mm, a);
    freeMemory(mm, c);
    freeMemory(mm, d);
    printStatus(mm, "todo libre");

    return 0;
}