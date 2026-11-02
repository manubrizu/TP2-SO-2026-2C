// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <programs.h>
#include <stdio.h>

uint64_t nice(uint64_t argc, char *argv[]) {
    uint64_t pid, priority;
    if (argc != 2 || !parseUint(argv[0], &pid) || !parseUint(argv[1], &priority)) {
        printf("uso: nice <pid> <0-2>\n");
        return -1;
    }
    if (sys_nice((int64_t) pid, priority) < 0) {
        printf("nice: pid o prioridad invalidos\n");
        return -1;
    }
    return 0;
}