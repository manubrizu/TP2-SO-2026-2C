#ifndef USER_MEMORY_H
#define USER_MEMORY_H

#include <process.h>
#include <stdint.h>

void *userAlloc(PCB *owner, uint64_t size);
int64_t userFree(PCB *owner, void *ptr);
void userFreeAll(PCB *owner);

#endif