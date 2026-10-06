#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>
#include <process.h>

void initScheduler();

//Agrega un proceso ready a la cola del scheduler
void schedulerAdd(PCB *pcb);

//Devuelve el proceso que se esta ejecutando actualmente
PCB *getCurrentProcess();

//La llama el _irq00Handler (timer interrupt): recibe rsp del proceso saliente, devuelve rsp del entrante
uint64_t schedule(uint64_t currentRsp);

//cede cpu voluntariamente
void yield();

#endif