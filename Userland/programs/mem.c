// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <programs.h>
#include <stdio.h>

uint64_t mem(uint64_t argc, char *argv[]) {
    MemStatus st;
    sys_mem_status(&st);

    printf("Total:        %u KB\n", (unsigned) (st.total / 1024));
    printf("Ocupada:      %u KB\n", (unsigned) (st.used  / 1024));
    printf("Libre:        %u KB\n", (unsigned) (st.free  / 1024));
    printf("Mayor hueco:  %u KB\n", (unsigned) (st.largestFree / 1024));
    printf("Bloques:      %u ocupados / %u libres\n",
           (unsigned) st.usedBlocks, (unsigned) st.freeBlocks);
    printf("Overhead:     %u bytes\n", (unsigned) st.overhead);
    return 0;
}