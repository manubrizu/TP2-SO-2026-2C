#include <scheduler.h>

static PCB *current = NULL;

void initScheduler(void) {
    current = NULL;
}

void schedulerAdd(PCB *pcb) {
    (void) pcb;   // TODO: encolar en la lista de READY
}

PCB *getCurrentProcess(void) {
    return current;
}

uint64_t schedule(uint64_t currentRsp) {
    return currentRsp;   // TODO: elegir el siguiente proceso. Por ahora no cambia de contexto.
}

void yield(void) {
    // TODO: forzar un context switch
}