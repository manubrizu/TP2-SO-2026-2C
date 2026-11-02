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

static int tryLock(volatile uint32_t *lock) {
    return _xchg(lock, 1) == 0; // devuelve 1 si estaba libre y lo ocupó
}

static void unlock(volatile uint32_t *lock) {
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
        pcb->waitSemaphoreResult = -1;
        pcb->waitingSemaphore = -1;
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

int64_t semOpen(const char *name, uint64_t initialValue) {
    if (!validName(name)) {
        return -1;
    }
    pid_t pid = getPid();
    if (pid <= IDLE_PID || pid >= MAX_PROCESSES) {
        return -1;
    }
    if (!tryLock(&tableLock)) {
        return -1;
    }
    int64_t index = findSemaphore(name);
    if (index != -1) { // ya existe el semáforo
        Semaphore *sem = &semaphores[index];
        if (!tryLock(&sem->lock)) { // si esta ocupado, libera el lock de la tabla y falla
            unlock(&tableLock); // solo tableLock porque sem->lock nunca lo tomó
            return -1;
        }
        if (sem->openCount == UINT64_MAX) { // no se puede abrir más y falla (si nos pasamos vuelve a 0, lo cual es incorrecto)
            unlock(&sem->lock);
            unlock(&tableLock);
            return -1;
        }
        sem->openCount++;
        sem->opensByPid[pid]++;
        unlock(&sem->lock);
        unlock(&tableLock);
        return 0;
    }
    index = findFreeSemaphore();
    if (index == -1) { // tabla llena
        unlock(&tableLock);
        return -1;
    }
    Semaphore *sem = &semaphores[index];
    strCopy(sem->name, name, MAX_SEM_NAME);
    sem->value = initialValue;
    sem->openCount = 1;
    memset(sem->opensByPid, 0, sizeof(sem->opensByPid));
    sem->opensByPid[pid] = 1;
    sem->lock = 0;
    sem->queueHead = 0;
    sem->queueCount = 0;
    sem->active = 1;
    unlock(&tableLock);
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
    if (!tryLock(&tableLock)) {
        return -1;
    }
    int64_t index = findSemaphore(name);
    if (index == -1) {
        unlock(&tableLock);
        return -1;
    }
    Semaphore *sem = &semaphores[index];
    if (!tryLock(&sem->lock)) {
        unlock(&tableLock);
        return -1;
    }
    if (sem->value > 0) {
        sem->value--;
        unlock(&sem->lock);
        unlock(&tableLock);
        return 0;
    }
    // si hay que esperar, verificar que haya lugar en la cola
    if (sem->queueCount == MAX_PROCESSES) {
        unlock(&sem->lock);
        unlock(&tableLock);
        return -1;
    }
    uint64_t tail = (sem->queueHead + sem->queueCount) % MAX_PROCESSES;
    sem->waitingPids[tail] = pcb->pid;
    sem->queueCount++;
    pcb->waitingSemaphore = index;
    pcb->waitSemaphoreResult = 0;
    pcb->state = BLOCKED;

    unlock(&sem->lock);
    unlock(&tableLock);

    while (pcb->waitSemaphoreResult == 0) {
        pcb->state = BLOCKED;
        yield();
    }
    int64_t result = (pcb->waitSemaphoreResult == 1) ? 0 : -1;
    pcb->waitingSemaphore = -1;
    pcb->waitSemaphoreResult = 0;
    return result;
}

int64_t semPost(const char *name) {
    if (!validName(name)) {
        return -1;
    }
    if (!tryLock(&tableLock)) {
        return -1;
    }
    int64_t index = findSemaphore(name);
    if (index == -1) {
        unlock(&tableLock);
        return -1;
    }
    Semaphore *sem = &semaphores[index];
    if (!tryLock(&sem->lock)) {
        unlock(&tableLock);
        return -1;
    }
    while (sem->queueCount > 0) {
        pid_t pid = sem->waitingPids[sem->queueHead];
        sem->queueHead = (sem->queueHead + 1) % MAX_PROCESSES;
        sem->queueCount--;
        PCB *pcb = getProcess(pid);
        if (pcb == NULL || pcb->state == ZOMBIE || pcb->waitingSemaphore != index || pcb->waitSemaphoreResult != 0) {
            continue;
        }
        pcb->waitSemaphoreResult = 1;
        if (pcb->state == BLOCKED) {
            pcb->state = READY;
        }
        unlock(&sem->lock);
        unlock(&tableLock);
        return 0;
    }
    if (sem->value == UINT64_MAX) {
        unlock(&sem->lock);
        unlock(&tableLock);
        return -1;
    }
    sem->value++;
    unlock(&sem->lock);
    unlock(&tableLock);
    return 0;
}

int64_t semClose(const char *name) {
    if (!validName(name)) {
        return -1;
    }
    pid_t pid = getPid();
    if (pid <= IDLE_PID || pid >= MAX_PROCESSES) {
        return -1;
    }
    if (!tryLock(&tableLock)) {
        return -1;
    }
    int64_t index = findSemaphore(name);
    if (index == -1) {
        unlock(&tableLock);
        return -1;
    }
    Semaphore *sem = &semaphores[index];
    if (!tryLock(&sem->lock)) {
        unlock(&tableLock);
        return -1;
    }
    if (sem->opensByPid[pid] == 0) {
        unlock(&sem->lock);
        unlock(&tableLock);
        return -1;
    }
    sem->opensByPid[pid]--;
    sem->openCount--;
    if (sem->openCount == 0) {
        destroySemaphore(sem, index);
    }
    unlock(&sem->lock);
    unlock(&tableLock);
    return 0;
}

void semRemoveWaiter(PCB *pcb) {
    if (pcb == NULL || pcb->waitingSemaphore < 0 || pcb->waitingSemaphore >= MAX_SEMAPHORES) {
        return;
    }
    if (!tryLock(&tableLock)) {
        return;
    }
    int64_t index = pcb->waitingSemaphore;
    Semaphore *sem = &semaphores[index];
    if (!sem->active) {
        pcb->waitingSemaphore = -1;
        pcb->waitSemaphoreResult = -1;
        unlock(&tableLock);
        return;
    }
    if (!tryLock(&sem->lock)) {
        unlock(&tableLock);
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
    int returnPermit = (pcb->waitSemaphoreResult == 1);
    char name[MAX_SEM_NAME];
    strCopy(name, sem->name, MAX_SEM_NAME);
    pcb->waitingSemaphore = -1;
    pcb->waitSemaphoreResult = -1;
    unlock(&sem->lock);
    unlock(&tableLock);
    if (returnPermit) {
        semPost(name);
    }
}

void semCloseAll(PCB *pcb) {
    if (pcb == NULL || pcb->pid <= IDLE_PID || pcb->pid >= MAX_PROCESSES) {
        return;
    }
    if (!tryLock(&tableLock)) {
        return;
    }
    for (int64_t index = 0; index < MAX_SEMAPHORES; index++) {
        Semaphore *sem = &semaphores[index];
        if (!sem->active || sem->opensByPid[pcb->pid] == 0) {
            continue;
        }
        if (!tryLock(&sem->lock)) {
            unlock(&tableLock);
            return;
        }
        sem->openCount -= sem->opensByPid[pcb->pid];
        sem->opensByPid[pcb->pid] = 0;
        if (sem->openCount == 0) {
            destroySemaphore(sem, index);
        }
        unlock(&sem->lock);
    }
    unlock(&tableLock);
}