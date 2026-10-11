#include <programs.h>
#include <stdio.h>

uint64_t kill(uint64_t argc, char *argv[]) {
    uint64_t pid;
    if (argc != 1 || !parseUint(argv[0], &pid)) {
        printf("uso: kill <pid>\n");
        return -1;
    }
    if (sys_kill((int64_t) pid) < 0) {
        printf("kill: no se pudo matar el proceso %d\n", (int) pid);
        return -1;
    }
    return 0;
}