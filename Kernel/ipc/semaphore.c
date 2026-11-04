// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include "../include/semaphore.h"
#include <scheduler.h>
#include <lib.h>
typedef struct {
    uint8_t active;
    char name[MAX_SEM_NAME];
    uint64_t value;
    uint64_t openCount;
    uint64_t opensByPid[MAX_PROCESSES]; // cuantas aperturas tiene cada proceso
    volatile uint32_t lock;
    pid_t waitingPids[MAX_PROCESSES];
    uint64_t queueHead;
    uint64_t queueCount;
} Semaphore;

static Semaphore semaphores[MAX_SEMAPHORES];
static volatile uint32_t tableLock;

static void acquire(volatile uint32_t *lock) {
    while (_xchg(lock, 1) != 0) {}
}

static void release(volatile uint32_t *lock) {
    _xchg(lock, 0);
}

static int validName(const char *name) {
    if (name == NULL || name[0] == '\0') {
        return 0;
    }
    for (uint64_t i = 0; i < MAX_SEM_NAME; i++) {
        if (name[i] == '\0') {
            return 1;
        }
    }
    return 0;
}

static int64_t findSemaphore(const char *name) {
    for (uint64_t i = 0; i < MAX_SEMAPHORES; i++) {
        if (semaphores[i].active && strCompare(semaphores[i].name, name) == 0) {
            return (int64_t) i;
        }
    }
    return -1;
}

static int64_t findFreeSemaphore(void) {
    for (uint64_t i = 0; i < MAX_SEMAPHORES; i++) {
        if (!semaphores[i].active) {
            return (int64_t) i;
        }
    }
    return -1;
}

// requiere ambos locks tomados y openCount == 0
static void destroySemaphore(Semaphore *sem, int64_t index) {
    for (pid_t pid = 0; pid < MAX_PROCESSES; pid++) {
        PCB *pcb = getProcess(pid);
        if (pcb == NULL || pcb->state == ZOMBIE || pcb->waitingSemaphore != index) {
            continue;
        }
        pcb->waitSemaphoreResult = WAIT_CANCELLED;
        pcb->waitingSemaphore = NO_SEMAPHORE;
        if (pcb->state == BLOCKED) {
            pcb->state = READY;
        }
    }
    sem->queueHead = 0;
    sem->queueCount = 0;
    sem->value = 0;
    sem->name[0] = '\0';
    sem->active = 0;
}

// requiere ambos locks tomados
static int64_t postLocked(Semaphore *sem, int64_t index) {
    while (sem->queueCount > 0) {
        pid_t pid = sem->waitingPids[sem->queueHead];
        sem->queueHead = (sem->queueHead + 1) % MAX_PROCESSES;
        sem->queueCount--;
        PCB *pcb = getProcess(pid);
        if (pcb == NULL || pcb->state == ZOMBIE || pcb->waitingSemaphore != index || pcb->waitSemaphoreResult != WAIT_PENDING) {
            continue;
        }
        pcb->waitSemaphoreResult = WAIT_ACQUIRED;
        if (pcb->state == BLOCKED) {
            pcb->state = READY;
        }
        return 0;
    }
    if (sem->value == UINT64_MAX) {
        return -1;
    }
    sem->value++;
    return 0;
}

int64_t semOpen(const char *name, uint64_t initialValue) {
    if (!validName(name)) {
        return -1;
    }
    pid_t pid = getPid();
    if (pid <= IDLE_PID || pid >= MAX_PROCESSES) {
        return -1;
    }
    acquire(&tableLock);
    int64_t index = findSemaphore(name);
    if (index != -1) { // ya existe el semáforo
        Semaphore *sem = &semaphores[index];
        acquire(&sem->lock);
        if (sem->openCount == UINT64_MAX) { // no se puede abrir más y falla (si nos pasamos vuelve a 0, lo cual es incorrecto)
            release(&sem->lock);
            release(&tableLock);
            return -1;
        }
        sem->openCount++;
        sem->opensByPid[pid]++;
        release(&sem->lock);
        release(&tableLock);
        return 0;
    }
    index = findFreeSemaphore();
    if (index == -1) { // tabla llena
        release(&tableLock);
        return -1;
    }
    Semaphore *sem = &semaphores[index];
    strCopy(sem->name, name, MAX_SEM_NAME);
    sem->value = initialValue;
    sem->openCount = 1;
    memset(sem->opensByPid, 0, sizeof(sem->opensByPid));
    sem->opensByPid[pid] = 1;
    sem->queueHead = 0;
    sem->queueCount = 0;
    sem->active = 1;
    release(&tableLock);
    return 0;
}

int64_t semWait(const char *name) {
    if (!validName(name)) {
        return -1;
    }
    PCB *pcb = getCurrentProcess();
    if (pcb == NULL || pcb->pid == IDLE_PID) {
        return -1;
    }
    acquire(&tableLock);
    int64_t index = findSemaphore(name);
    if (index == -1) {
        release(&tableLock);
        return -1;
    }
    Semaphore *sem = &semaphores[index];
    acquire(&sem->lock);
    if (sem->value > 0) {
        sem->value--;
        release(&sem->lock);
        release(&tableLock);
        return 0;
    }
    // si hay que esperar, verificar que haya lugar en la cola
    if (sem->queueCount == MAX_PROCESSES) {
        release(&sem->lock);
        release(&tableLock);
        return -1;
    }
    uint64_t tail = (sem->queueHead + sem->queueCount) % MAX_PROCESSES;
    sem->waitingPids[tail] = pcb->pid;
    sem->queueCount++;
    pcb->waitingSemaphore = index;
    pcb->waitSemaphoreResult = WAIT_PENDING;
    release(&tableLock);
    while (pcb->waitSemaphoreResult == WAIT_PENDING) {  // no hace espera activa, el scheduler no elige procesos bloqueados
        pcb->state = BLOCKED;
        release(&sem->lock);
        yield();
        acquire(&sem->lock);
    }
    int64_t result = (pcb->waitSemaphoreResult == WAIT_ACQUIRED) ? 0 : -1;
    pcb->waitingSemaphore = NO_SEMAPHORE;
    pcb->waitSemaphoreResult = WAIT_PENDING;
    release(&sem->lock);
    return result;
}

int64_t semPost(const char *name) {
    if (!validName(name)) {
        return -1;
    }
    acquire(&tableLock);
    int64_t index = findSemaphore(name);
    if (index == -1) {
        release(&tableLock);
        return -1;
    }
    Semaphore *sem = &semaphores[index];
    acquire(&sem->lock);
    int64_t result = postLocked(sem, index);
    release(&sem->lock);
    release(&tableLock);
    return result;
}

int64_t semClose(const char *name) {
    if (!validName(name)) {
        return -1;
    }
    pid_t pid = getPid();
    if (pid <= IDLE_PID || pid >= MAX_PROCESSES) {
        return -1;
    }
    acquire(&tableLock);
    int64_t index = findSemaphore(name);
    if (index == -1) {
        release(&tableLock);
        return -1;
    }
    Semaphore *sem = &semaphores[index];
    acquire(&sem->lock);
    if (sem->opensByPid[pid] == 0) {
        release(&sem->lock);
        release(&tableLock);
        return -1;
    }
    sem->opensByPid[pid]--;
    sem->openCount--;
    if (sem->openCount == 0) {
        destroySemaphore(sem, index);
    }
    release(&sem->lock);
    release(&tableLock);
    return 0;
}

void semRemoveWaiter(PCB *pcb) {
    if (pcb == NULL || pcb->waitingSemaphore < 0 || pcb->waitingSemaphore >= MAX_SEMAPHORES) {
        return;
    }
    acquire(&tableLock);
    int64_t index = pcb->waitingSemaphore;
    Semaphore *sem = &semaphores[index];
    if (!sem->active) {
        pcb->waitingSemaphore = NO_SEMAPHORE;
        pcb->waitSemaphoreResult = WAIT_CANCELLED;
        release(&tableLock);
        return;
    }
    acquire(&sem->lock);
    if (pcb->waitingSemaphore != index) { // pudo haber cambiado antes de tomar el lock
        release(&sem->lock);
        release(&tableLock);
        return;
    }
    for (uint64_t i = 0; i < sem->queueCount; i++) { // busca al proceso en la cola
        uint64_t position = (sem->queueHead + i) % MAX_PROCESSES;
        if (sem->waitingPids[position] != pcb->pid) {
            continue;
        }
        for (uint64_t j = i; j + 1 < sem->queueCount; j++) { // mueve los siguientes hacia atrás para cubrir el lugar eliminado
            uint64_t destination = (sem->queueHead + j) % MAX_PROCESSES;
            uint64_t source = (sem->queueHead + j + 1) % MAX_PROCESSES;
            sem->waitingPids[destination] = sem->waitingPids[source];
        }
        sem->queueCount--;
        break;
    }
    if (pcb->waitSemaphoreResult == WAIT_ACQUIRED) { // ya habían dado el permiso, se lo pasa a otro
        postLocked(sem, index);
    }
    pcb->waitingSemaphore = NO_SEMAPHORE;
    pcb->waitSemaphoreResult = WAIT_CANCELLED;
    release(&sem->lock);
    release(&tableLock);
}

void semCloseAll(PCB *pcb) {
    if (pcb == NULL || pcb->pid <= IDLE_PID || pcb->pid >= MAX_PROCESSES) {
        return;
    }
    acquire(&tableLock);
    for (int64_t index = 0; index < MAX_SEMAPHORES; index++) {
        Semaphore *sem = &semaphores[index];
        if (!sem->active || sem->opensByPid[pcb->pid] == 0) {
            continue;
        }
        acquire(&sem->lock);
        sem->openCount -= sem->opensByPid[pcb->pid];
        sem->opensByPid[pcb->pid] = 0;
        if (sem->openCount == 0) {
            destroySemaphore(sem, index);
        }
        release(&sem->lock);
    }
    release(&tableLock);
}