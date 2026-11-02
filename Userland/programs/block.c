// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <programs.h>
#include <stdio.h>

#define MAX_PS 64
#define STATE_BLOCKED 2

uint64_t block(uint64_t argc, char *argv[]) {
    uint64_t pid;
    if (argc != 1 || !parseUint(argv[0], &pid)) {
        printf("uso: block <pid>\n");
        return -1;
    }

    ProcessInfo *list = sys_malloc(MAX_PS * sizeof(ProcessInfo));
    if (list == NULL) {
        printf("block: sin memoria\n");
        return -1;
    }

    uint64_t count = sys_ps(list, MAX_PS);
    int found = 0;
    int blocked = 0;
    for (uint64_t i = 0; i < count; i++) {
        if ((uint64_t) list[i].pid == pid) {
            found = 1;
            blocked = (list[i].state == STATE_BLOCKED);
        }
    }
    sys_free(list);

    if (!found) {
        printf("block: el proceso %d no existe\n", (int) pid);
        return -1;
    }

    int64_t result = blocked ? sys_unblock((int64_t) pid) : sys_block((int64_t) pid);
    if (result < 0) {
        printf("block: no se pudo cambiar el estado de %d\n", (int) pid);
        return -1;
    }
    return 0;
}