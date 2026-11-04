// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <programs.h>
#include <stdio.h>

static int isVowel(int c) {
    switch (c) {
        case 'a': case 'e': case 'i': case 'o': case 'u':
        case 'A': case 'E': case 'I': case 'O': case 'U':
            return 1;
        default:
            return 0;
    }
}

uint64_t filter(uint64_t argc, char *argv[]) {
    (void) argv;
    if (argc != 0) {
        printf("uso: filter\n");
        return -1;
    }

    int c;
    while ((c = getChar()) != EOF) {
        if (!isVowel(c)) {
            putChar((char) c);
        }
    }

    return 0;
}