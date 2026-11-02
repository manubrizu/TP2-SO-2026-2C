// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <programs.h>
#include <stdio.h>

uint64_t wc(uint64_t argc, char *argv[]) {
    (void) argv;
    if (argc != 0) {
        printf("uso: wc\n");
        return -1;
    }

    unsigned int lines = 0;
    int c;
    while ((c = getChar()) != EOF) {
        if (c == '\n') {
            lines++;
        }
    }

    printf("%u\n", lines);
    return 0;
}