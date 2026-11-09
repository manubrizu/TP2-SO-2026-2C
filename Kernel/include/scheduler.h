#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <process.h>
#include <stdint.h>

void initScheduler();

// Devuelve el proceso que se esta ejecutando actualmente
PCB *getCurrentProcess();

// La llama el _irq00Handler (timer interrupt): recibe rsp del proceso saliente, devuelve rsp del entrante
uint64_t schedule(uint64_t currentRsp);

// cede cpu voluntariamente
void yield();

#endif