#include <stdint.h>

extern char bss;
extern char endOfBinary;

extern int main(void);
extern void * memset(void * destination, int32_t c, uint64_t length);

void _start(void) {
    memset(&bss, 0, (uint64_t)(&endOfBinary - &bss));

    main();

    while (1);
}