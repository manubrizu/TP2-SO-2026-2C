// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <MemoryManager.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define HEAP_BYTES (1 << 20)
static uint8_t mmRegion[4096];
static uint8_t heapRegion[HEAP_BYTES + 64];

#define N 400
int main(void) {
    MemoryManagerADT mm = createMemoryManager(mmRegion, heapRegion + 5, HEAP_BYTES);
    MemoryStatus s0, s;
    memoryStatus(mm, &s0);
    assert(s0.freeBlocks == 1 && s0.used == 0 && s0.free == s0.total);

    void *a = allocMemory(mm, 100), *b = allocMemory(mm, 4000), *c = allocMemory(mm, 32);
    assert(a && b && c && ((uintptr_t)a & 15) == 0);
    memset(a, 0xAA, 100); memset(b, 0xBB, 4000); memset(c, 0xCC, 32);
    freeMemory(mm, b);
    void *d = allocMemory(mm, 4000);
    assert(d == b);
    freeMemory(mm, d); freeMemory(mm, d);            // double free ignorado
    freeMemory(mm, (void*)heapRegion); freeMemory(mm, NULL);
    freeMemory(mm, a); freeMemory(mm, c);
    memoryStatus(mm, &s);
    assert(s.freeBlocks == 1 && s.used == 0 && s.free == s0.free);   // coalescing total
    assert(allocMemory(mm, s0.total) == NULL);
    assert(allocMemory(mm, s.largestFree) != NULL);
    freeMemory(mm, (uint8_t*)heapRegion + 5 + 16);   // puntero "valido" pero ya libre

    // stress aleatorio con patrones
    mm = createMemoryManager(mmRegion, heapRegion, HEAP_BYTES);
    void *p[N] = {0}; size_t sz[N] = {0}; uint8_t pat[N];
    srand(1);
    for (int it = 0; it < 200000; it++) {
        int i = rand() % N;
        if (p[i]) {
            for (size_t k = 0; k < sz[i]; k++) assert(((uint8_t*)p[i])[k] == pat[i]);
            freeMemory(mm, p[i]); p[i] = NULL;
        } else {
            sz[i] = 1 + rand() % 3000; pat[i] = rand();
            p[i] = allocMemory(mm, sz[i]);
            if (p[i]) memset(p[i], pat[i], sz[i]);
        }
        if (it % 5000 == 0) {                          // invariantes
            memoryStatus(mm, &s);
            assert(s.used + s.free == s.total);
        }
    }
    for (int i = 0; i < N; i++) if (p[i]) freeMemory(mm, p[i]);
    memoryStatus(mm, &s);
    printf("final: used=%zu free=%zu bloques=%zu/%zu\n", s.used, s.free, s.usedBlocks, s.freeBlocks);
    assert(s.used == 0 && s.freeBlocks == 1 && s.free == s.total);
    puts("OK");
    return 0;
}