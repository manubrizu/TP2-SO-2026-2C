#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <process.h>
#include <stdint.h>

void initScheduler();

PCB *getCurrentProcess();

// La llama el _irq00Handler (timer interrupt): recibe rsp del proceso saliente, devuelve rsp del entrante
uint64_t schedule(uint64_t currentRsp);

void yield();

#endif