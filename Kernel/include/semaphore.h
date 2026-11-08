#ifndef SEMAPHORE_H
#define SEMAPHORE_H

#include <stdint.h>
#include <process.h>

#define MAX_SEMAPHORES 64
#define MAX_SEM_NAME   32
#define NO_SEMAPHORE    (-1)
#define WAIT_PENDING    0
#define WAIT_ACQUIRED    1
#define WAIT_CANCELLED  (-1)

// Todas devuelven 0 si salió bien y -1 si hubo error
int64_t semOpen(const char *name, uint64_t initialValue);
int64_t semWait(const char *name);
int64_t semPost(const char *name);
int64_t semClose(const char *name);
int64_t semWaitProtected(const char *name);
int64_t semPostProtected(const char *name);

// La llama terminateProcess para sacar de la cola a un proceso que muere bloqueado
void semRemoveWaiter(PCB *pcb);

// La llama terminateProcess para cerrar todas las aperturas del proceso.
void semCloseAll(PCB *pcb);

#endif