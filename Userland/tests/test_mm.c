// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include "syscall.h"
#include "test_util.h"
#include <stdio.h>
#include <lib.h>
#include <string.h>

#define MAX_BLOCKS 128
typedef struct MM_rq {
  void *address;
  uint32_t size;
} mm_rq;


uint64_t test_mm(uint64_t argc, char *argv[]) {

  mm_rq mm_rqs[MAX_BLOCKS];
  uint8_t rq;
  uint32_t total;
  uint64_t max_memory;

  if (argc != 1)
    return -1;

  int64_t requested = satoi(argv[0]);
  if (requested <= 0)
    return -1;

  uint64_t available = my_mem_free();
  if ((uint64_t) requested > available) {
    printf("test_mm: advertencia, se pidieron mas bytes de los disponibles (%u libres). "
           "El test puede quedar esperando memoria; terminarlo con Ctrl+C o kill\n",
           (unsigned) available);
  }

  max_memory = (uint64_t) requested;

  while (1) {
    rq = 0;
    total = 0;

    // Request as many blocks as we can
    while (rq < MAX_BLOCKS && total < max_memory) {
      mm_rqs[rq].size = GetUniform(max_memory - total - 1) + 1;
      mm_rqs[rq].address = malloc(mm_rqs[rq].size);

      if (mm_rqs[rq].address) {
        total += mm_rqs[rq].size;
        rq++;
      }
    }

    // Set
    uint32_t i;
    for (i = 0; i < rq; i++)
      if (mm_rqs[i].address)
        memset(mm_rqs[i].address, i, mm_rqs[i].size);

    // Check
    for (i = 0; i < rq; i++)
      if (mm_rqs[i].address)
        if (!memcheck(mm_rqs[i].address, i, mm_rqs[i].size)) {
          printf("test_mm ERROR\n");
          return -1;
        }

    // Free
    for (i = 0; i < rq; i++)
      if (mm_rqs[i].address)
        free(mm_rqs[i].address);
  }
}