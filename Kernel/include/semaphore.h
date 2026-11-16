#ifndef SEMAPHORE_H
#define SEMAPHORE_H

#include <process.h>
#include <stdint.h>

#define MAX_SEMAPHORES 64
#define MAX_SEM_NAME 32
#define NO_SEMAPHORE (-1)
#define WAIT_PENDING 0
#define WAIT_ACQUIRED 1
#define WAIT_CANCELLED (-1)

typedef struct {
	char name[MAX_SEM_NAME];
	uint64_t value;
	uint64_t openCount;
	uint64_t queueCount;
} SemInfo;

// Todas devuelven 0 si salió bien y -1 si hubo error
int64_t semOpen(const char *name, uint64_t initialValue);
int64_t semWait(const char *name);
int64_t semPost(const char *name);
int64_t semClose(const char *name);
int64_t semWaitProtected(const char *name);
int64_t semPostProtected(const char *name);

void semRemoveWaiter(PCB *pcb);
void semCloseAll(PCB *pcb);

uint64_t semsInfo(SemInfo *out);

#endif