#include <semaphore.h>

int64_t semOpen(const char *name, uint64_t initialValue) {
    (void) name;
    (void) initialValue;
    return -1;
}

int64_t semWait(const char *name) {
    (void) name;
    return -1;
}

int64_t semPost(const char *name) {
    (void) name;
    return -1;
}

int64_t semClose(const char *name) {
    (void) name;
    return -1;
}

void semRemoveWaiter(PCB *pcb) {
    (void) pcb;
}