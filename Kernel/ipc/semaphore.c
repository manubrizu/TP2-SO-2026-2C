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

static int validPid(pid_t pid) {
    return pid > IDLE_PID && pid < MAX_PROCESSES;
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

// devuelve el semaforo con ambos locks tomados
static Semaphore *lockSemaphore(const char *name, int64_t *index) {
    if (!validName(name)) {
        return NULL;
    }
    acquire(&tableLock);
    *index = findSemaphore(name);
    if (*index == -1) {
        release(&tableLock);
        return NULL;
    }
    Semaphore *sem = &semaphores[*index];
    acquire(&sem->lock);
    return sem;
}

static void unlockSemaphore(Semaphore *sem) {
    release(&sem->lock);
    release(&tableLock);
}

// estas funciones de queue requieren sem->lock
static uint64_t queuePosition(const Semaphore *sem, uint64_t offset) {
    return (sem->queueHead + offset) % MAX_PROCESSES;
}

static int enqueue(Semaphore *sem, pid_t pid) {
    if (sem->queueCount == MAX_PROCESSES) {
        return 0;
    }
    sem->waitingPids[queuePosition(sem, sem->queueCount)] = pid;
    sem->queueCount++;
    return 1;
}

static pid_t dequeue(Semaphore *sem) {
    pid_t pid = sem->waitingPids[sem->queueHead];
    sem->queueHead = queuePosition(sem, 1);
    sem->queueCount--;
    return pid;
}

static void removeFromQueue(Semaphore *sem, pid_t pid) {
    for (uint64_t i = 0; i < sem->queueCount; i++) {
        if (sem->waitingPids[queuePosition(sem, i)] != pid) {
            continue;
        }
        for (uint64_t j = i; j + 1 < sem->queueCount; j++) { // corre los siguientes un lugar para tapar el hueco
            sem->waitingPids[queuePosition(sem, j)] = sem->waitingPids[queuePosition(sem, j + 1)];
        }
        sem->queueCount--;
        return;
    }
}

static int isPendingWaiter(const PCB *pcb, int64_t index) {
    return pcb != NULL && pcb->state != ZOMBIE && pcb->waitingSemaphore == index
        && pcb->waitSemaphoreResult == WAIT_PENDING;
}

static void wakeWaiter(PCB *pcb, int8_t result) {
    pcb->waitSemaphoreResult = result;
    if (pcb->state == BLOCKED) {
        pcb->state = READY;
    }
}

// requiere ambos locks tomados y openCount == 0
static void destroySemaphore(Semaphore *sem, int64_t index) {
    for (pid_t pid = 0; pid < MAX_PROCESSES; pid++) {
        PCB *pcb = getProcess(pid);
        if (pcb != NULL && pcb->state != ZOMBIE && pcb->waitingSemaphore == index) {
            pcb->waitingSemaphore = NO_SEMAPHORE;
            wakeWaiter(pcb, WAIT_CANCELLED);
        }
    }
    sem->queueHead = 0;
    sem->queueCount = 0;
    sem->value = 0;
    sem->name[0] = '\0';
    sem->active = 0;
}

// requiere ambos locks tomados
// le pasa el permiso al primero de la queue o incrementa el valor
static int64_t postLocked(Semaphore *sem, int64_t index) {
    while (sem->queueCount > 0) {
        PCB *pcb = getProcess(dequeue(sem));
        if (isPendingWaiter(pcb, index)) {
            wakeWaiter(pcb, WAIT_ACQUIRED);
            return 0;
        }
    }
    if (sem->value == UINT64_MAX) {
        return -1;
    }
    sem->value++;
    return 0;
}

// requiere ambos locks tomados
static void dropOpens(Semaphore *sem, int64_t index, pid_t pid, uint64_t count) {
    sem->opensByPid[pid] -= count;
    sem->openCount -= count;
    if (sem->openCount == 0) {
        destroySemaphore(sem, index);
    }
}

// requiere tableLock
static int64_t createSemaphore(const char *name, uint64_t initialValue, pid_t pid) {
    int64_t index = findFreeSemaphore();
    if (index == -1) {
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
    return 0;
}

// requiere tableLock
static int64_t openExisting(Semaphore *sem, pid_t pid) {
    int64_t result = -1;
    acquire(&sem->lock);
    if (sem->openCount < UINT64_MAX) {
        sem->openCount++;
        sem->opensByPid[pid]++;
        result = 0;
    }
    release(&sem->lock);
    return result;
}


int64_t semOpen(const char *name, uint64_t initialValue) {
    pid_t pid = getPid();
    if (!validName(name) || !validPid(pid)) {
        return -1;
    }
    acquire(&tableLock);
    int64_t index = findSemaphore(name);
    int64_t result = (index == -1) ? createSemaphore(name, initialValue, pid) : openExisting(&semaphores[index], pid);
    release(&tableLock);
    return result;
}

int64_t semWait(const char *name) {
    PCB *pcb = getCurrentProcess();
    if (pcb == NULL || pcb->pid == IDLE_PID) {
        return -1;
    }
    int64_t index = -1;
    Semaphore *sem = lockSemaphore(name, &index);
    if (sem == NULL) {
        return -1;
    }
    if (sem->opensByPid[pcb->pid] == 0) {
        unlockSemaphore(sem);
        return -1;
    }
    if (sem->value > 0) {
        sem->value--;
        unlockSemaphore(sem);
        return 0;
    }
    if (!enqueue(sem, pcb->pid)) {
        unlockSemaphore(sem);
        return -1;
    }
    pcb->waitingSemaphore = index;
    pcb->waitSemaphoreResult = WAIT_PENDING;
    release(&tableLock);
    while (pcb->waitSemaphoreResult == WAIT_PENDING) { // no hace espera activa, el scheduler no elige procesos bloqueados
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
    pid_t pid = getPid();
    if (!validPid(pid)) {
        return -1;
    }
    int64_t index = -1;
    Semaphore *sem = lockSemaphore(name, &index);
    if (sem == NULL) {
        return -1;
    }
    if (sem->opensByPid[pid] == 0) {
        unlockSemaphore(sem);
        return -1;
    }
    int64_t result = postLocked(sem, index);
    unlockSemaphore(sem);
    return result;
}

int64_t semWaitProtected(const char *name) {
    int64_t result = semWait(name);

    if (result == 0) {
        PCB *pcb = getCurrentProcess();
        pcb->killProtected = 1;
    }

    return result;
}

int64_t semPostProtected(const char *name) {
    PCB *pcb = getCurrentProcess();

    if (pcb == NULL || !pcb->killProtected) {
        return -1;
    }

    int64_t result = semPost(name);

    if (result != 0) {
        return -1;
    }

    pcb->killProtected = 0;

    if (pcb->pendingKill) {
        pcb->pendingKill = 0;
        killProcessImmediate(pcb->pid);
    }

    return 0;
}

int64_t semClose(const char *name) {
    pid_t pid = getPid();
    if (!validPid(pid)) {
        return -1;
    }
    int64_t index = -1;
    Semaphore *sem = lockSemaphore(name, &index);
    if (sem == NULL) {
        return -1;
    }
    int64_t result = -1;
    if (sem->opensByPid[pid] > 0) {
        dropOpens(sem, index, pid, 1);
        result = 0;
    }
    unlockSemaphore(sem);
    return result;
}

void semRemoveWaiter(PCB *pcb) {
    if (pcb == NULL || pcb->waitingSemaphore < 0 || pcb->waitingSemaphore >= MAX_SEMAPHORES) {
        return;
    }
    acquire(&tableLock);
    int64_t index = pcb->waitingSemaphore;
    Semaphore *sem = &semaphores[index];
    acquire(&sem->lock);
    if (sem->active) {
        removeFromQueue(sem, pcb->pid);
        if (pcb->waitSemaphoreResult == WAIT_ACQUIRED) { // ya tenia el permiso, se lo pasa a otro
            postLocked(sem, index);
        }
    }
    pcb->waitingSemaphore = NO_SEMAPHORE;
    pcb->waitSemaphoreResult = WAIT_CANCELLED;
    unlockSemaphore(sem);
}

void semCloseAll(PCB *pcb) {
    if (pcb == NULL || !validPid(pcb->pid)) {
        return;
    }
    acquire(&tableLock);
    for (int64_t index = 0; index < MAX_SEMAPHORES; index++) {
        Semaphore *sem = &semaphores[index];
        if (!sem->active || sem->opensByPid[pcb->pid] == 0) {
            continue;
        }
        acquire(&sem->lock);
        dropOpens(sem, index, pcb->pid, sem->opensByPid[pcb->pid]);
        release(&sem->lock);
    }
    release(&tableLock);
}