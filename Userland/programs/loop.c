// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <programs.h>
#include <stdio.h>

uint64_t loop(uint64_t argc, char *argv[]) {
    uint64_t seconds = 1;
    if (argc > 1 || (argc == 1 && (!parseUint(argv[0], &seconds) || seconds == 0))) {
        printf("uso: loop [segundos]\n");
        return -1;
    }

    int64_t pid = sys_getpid();
    uint64_t last = sys_get_msec();
    while (1) {
        uint64_t now = sys_get_msec();
        if (now - last >= seconds * 1000) {
            printf("Hola, soy el proceso %d\n", (int) pid);
            last = now;
        }
        sys_yield();
    }
    return 0;
}