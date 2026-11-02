// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <programs.h>

uint64_t divzero(uint64_t argc, char *argv[]) {
    __asm__ volatile (
        "mov $1, %%rax\n\t"
        "xor %%rdx, %%rdx\n\t"
        "xor %%rcx, %%rcx\n\t"
        "div %%rcx\n\t"
        : : : "rax", "rcx", "rdx"
    );
    return 0;   // no llega: la excepción mata al proceso
}

uint64_t invalidopcode(uint64_t argc, char *argv[]) {
    __asm__ volatile ("ud2");
    return 0;
}