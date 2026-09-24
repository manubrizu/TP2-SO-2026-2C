#include <cracker.h>

static uint64_t targetHash = 0;

void setTargetHash(uint64_t target) {
    targetHash = target;
}

uint64_t getTargetHash(void) {
    return targetHash;
}