// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <programs.h>
#include <stdio.h>

#define MAX_PS 64

static const char *stateName(int32_t state) {
    switch (state) {
        case 0:  return "RUNNING";
        case 1:  return "READY";
        case 2:  return "BLOCKED";
        case 3:  return "ZOMBIE";
        default: return "?";
    }
}

uint64_t ps(uint64_t argc, char *argv[]) {
    ProcessInfo *list = sys_malloc(MAX_PS * sizeof(ProcessInfo));
    if (list == NULL) {
        printf("ps: sin memoria\n");
        return -1;
    }

    uint64_t count = sys_ps(list, MAX_PS);
    printf("PID\tPPID\tPRIO\tFG\tESTADO\t\tNOMBRE\n");
    for (uint64_t i = 0; i < count; i++) {
        printf("%d\t%d\t%d\t%d\t%s\t\t%s\n",
               (int) list[i].pid, (int) list[i].parentPid,
               (int) list[i].priority, (int) list[i].foreground,
               stateName(list[i].state), list[i].name);
        printf("\tSP=");
        printHex(list[i].stackPointer);
        printf(" BP=");
        printHex(list[i].basePointer);
        printf("\n");
    }

    sys_free(list);
    return 0;
}