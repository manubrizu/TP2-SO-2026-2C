// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <lib.h>
#include <MemoryManager.h>
#include <process.h>
#include <scheduler.h>
#include <interrupts.h>
#include <userMemory.h>
#include "../include/semaphore.h"
#include <fd.h>

#define KERNEL_CS 0x08 //verificar con gdb
#define KERNEL_SS 0x00 //verificar, puede llegar a ser nulo
#define INITIAL_RFLAGS 0x202 //IF = 1 + bit 1 reservado

typedef struct StackFrame{

    uint64_t r15, r14, r13, r12, r11, r10, r9, r8;
    uint64_t rsi, rdi, rbp, rdx, rcx, rbx, rax;
    uint64_t rip, cs, rflags, rsp, ss;

} StackFrame;

//NULL = slot libre. Indice = pid
static PCB *processes[MAX_PROCESSES];
static pid_t foregroundPid = NO_PID;

static char **copyArguments(uint64_t argc, char *argv[]);
static void freeArguments(uint64_t argc, char **argv);
static uint64_t buildInitialStack(void * stackBase, ProcessEntry entry, uint64_t argc, char **argv);
static void processTrampoline(ProcessEntry entry, uint64_t argc, char **argv);
static pid_t findFreePid();
static void freeProcess(PCB *pcb);
static void terminateProcess(PCB *pcb, int64_t returnValue);
static void orphanChildren(PCB *pcb);
static void wakeParent(PCB *child);
static void reapOrphanZombies();
static uint8_t isForegroundJob(PCB *pcb);
static uint8_t isInForegroundJob(PCB *pcb);
static uint8_t isDescendantOf(PCB *pcb, pid_t ancestor);
static void killMarked(const uint8_t marked[MAX_PROCESSES]);
static int64_t killSingleProcess(pid_t pid);

void initProcesses(){
    for(int i = 0; i < MAX_PROCESSES; i++){
        processes[i] = NULL;
    }
}

pid_t createProcessWithIO(ProcessEntry entry, uint64_t argc, char **argv, const char *name, const ProcessIO *io){
    PCB *parent = getCurrentProcess();
    uint8_t foreground = (io != NULL && io->foreground);

    if(io != NULL){
        if(io->stdinFd != INHERIT_FD && !fdIsReadable(parent, (uint64_t) io->stdinFd)){
            return NO_PID;
        }
        if(io->stdoutFd != INHERIT_FD && !fdIsWritable(parent, (uint64_t) io->stdoutFd)){
            return NO_PID;
        }
    }

    pid_t pid = createProcess(entry, argc, argv, name, DEFAULT_PRIORITY, foreground);
    if(pid == NO_PID || io == NULL){
        return pid;
    }

    PCB *child = getProcess(pid);
    if(io->stdinFd != INHERIT_FD){
        fdDuplicate(parent, (uint64_t) io->stdinFd, child, STDIN);
    }
    if(io->stdoutFd != INHERIT_FD){
        fdDuplicate(parent, (uint64_t) io->stdoutFd, child, STDOUT);
    }
    return pid;
}

pid_t createProcess(ProcessEntry entry, uint64_t argc, char **argv, const char * name, uint8_t priority, uint8_t foreground){
    if(entry == NULL || priority > HIGHEST_PRIORITY){
        return NO_PID;
    }

    reapOrphanZombies();

    pid_t pid = findFreePid();
    if(pid == NO_PID){
        return NO_PID;
    }

    PCB *pcb = allocMemory(kernelMemoryManager, sizeof(PCB));
    if(pcb == NULL){
        return NO_PID;
    }

    pcb->stackBase = allocMemory(kernelMemoryManager, STACK_SIZE);
    if(pcb->stackBase == NULL){
        freeMemory(kernelMemoryManager, pcb);
        return NO_PID;
    }

    pcb->argv = copyArguments(argc, argv);
    if(pcb->argv == NULL){
        freeMemory(kernelMemoryManager, pcb->stackBase);
        freeMemory(kernelMemoryManager, pcb);
        return NO_PID;
    }

    PCB *parent = getCurrentProcess();
    pcb->pid = pid;
    pcb->parentPid = (parent == NULL) ? NO_PID : parent->pid;
    strCopy(pcb->name, name == NULL ? "unnamed" : name, MAX_NAME_LENGTH);
    pcb->state = READY;
    pcb->priority = priority;
    pcb->foreground = foreground;
    pcb->argc = argc;
    pcb->returnValue = 0;
    pcb->waitingFor = NO_PID;
    pcb->rsp = buildInitialStack(pcb->stackBase, entry, argc, pcb->argv);
    pcb->waitingSemaphore = NO_SEMAPHORE;
    pcb->waitSemaphoreResult = WAIT_PENDING;
    pcb->allocations = NULL;
    pcb->waitingPipe = NO_PIPE;
    pcb->manuallyBlocked = 0;
    pcb->killProtected = 0;
    pcb->pendingKill = 0;
    fdInherit(pcb, parent);
    processes[pid] = pcb;
    //Solo el fg actual puede ceder el teclado
    if(foreground && (parent == NULL || parent->pid == foregroundPid)){
        foregroundPid = pid;
    }

    return pid;
}

void exitProcess(int64_t returnValue){
    _cli();
    terminateProcess(getCurrentProcess(), returnValue); //La liberacion de memoria la hace el padre al hacer waitPid
    yield();
}

pid_t getPid(){
    PCB *current = getCurrentProcess();
    return (current == NULL) ? NO_PID : current->pid;
}

PCB *getProcess(pid_t pid){
    if(pid < 0 || pid >= MAX_PROCESSES){
        return NULL;
    }
    return processes[pid];
}

int64_t killProcess(pid_t pid){
    PCB *pcb = getProcess(pid);

    if(pcb == NULL || pid == IDLE_PID || pcb->state == ZOMBIE){
        return -1;
    }

    if(pcb->killProtected){
        pcb->pendingKill = 1;
        return 0;
    }

    return killSingleProcess(pid);
}

int64_t killProcessTree(pid_t pid){
    PCB *root = getProcess(pid);

    if(root == NULL || pid == IDLE_PID || root->state == ZOMBIE){
        return -1;
    }

    if(root->killProtected){
        root->pendingKill = 1;
        return 0;
    }

    uint8_t inTree[MAX_PROCESSES];

    for(pid_t p = 0; p < MAX_PROCESSES; p++){
        inTree[p] = isDescendantOf(getProcess(p), pid);
    }

    killMarked(inTree);

    return 0;
}

int64_t killProcessImmediate(pid_t pid){
    PCB *pcb = getProcess(pid);

    if(pcb == NULL || pid == IDLE_PID || pcb->state == ZOMBIE){
        return -1;
    }

    return killSingleProcess(pid);
}

int64_t blockProcess(pid_t pid){
    PCB *pcb = getProcess(pid);
    if(pcb == NULL || pid == IDLE_PID || pcb->state == ZOMBIE || pcb->state == BLOCKED){
        return -1;
    }

    pcb->manuallyBlocked = 1;
    pcb->state = BLOCKED;
    if(pcb == getCurrentProcess()){
        yield();
    }
    return 0;
}

int64_t unblockProcess(pid_t pid){
    PCB *pcb = getProcess(pid);
    if(pcb == NULL || pcb->state != BLOCKED || !pcb->manuallyBlocked){
        return -1;
    }

    pcb->manuallyBlocked = 0;
    pcb->state = READY;
    

    return 0;
}

int64_t setPriority(pid_t pid, uint8_t priority){
    PCB *pcb = getProcess(pid);
    if(pcb == NULL || pid == IDLE_PID || pcb->state == ZOMBIE || priority > HIGHEST_PRIORITY){
        return -1;
    }

    pcb->priority = priority;
    return 0;
}

int64_t waitPid(pid_t pid){
    PCB *self = getCurrentProcess();
    PCB *child = getProcess(pid);
    if(child == NULL || child->parentPid != self->pid){
        return -1;
    }

    while(child->state != ZOMBIE){
        self->waitingFor = pid;
        self->state = BLOCKED;
        yield();
    }
    self->waitingFor = NO_PID;

    int64_t returnValue = child->returnValue;
    freeProcess(child);
    return returnValue;
}

pid_t reapZombieChild(){
    PCB *self = getCurrentProcess();
    for(pid_t pid = 0; pid < MAX_PROCESSES; pid++){
        PCB *pcb = processes[pid];
        if(pcb != NULL && pcb->parentPid == self->pid && pcb->state == ZOMBIE){
            freeProcess(pcb);
            return pid;
        }
    }   
    return NO_PID;
}

void waitChildren(){
    PCB *self = getCurrentProcess();
    for(pid_t pid = 0; pid < MAX_PROCESSES; pid++){
        PCB *pcb = getProcess(pid);
        if(pcb != NULL && pcb->parentPid == self->pid){
            waitPid(pid);
        }
    }
}

uint64_t getProcessList(ProcessInfo *buffer, uint64_t maxCount){
    uint64_t count = 0;
    for(pid_t pid = 0; pid < MAX_PROCESSES && count < maxCount; pid++){
        PCB *pcb = processes[pid];
        if(pcb == NULL){
            continue;
        }

        ProcessInfo *info = &buffer[count++];
        info->pid = pcb->pid;
        info->parentPid = pcb->parentPid;
        strCopy(info->name, pcb->name, MAX_NAME_LENGTH);
        info->state = pcb->state;
        info->priority = pcb->priority;
        info->foreground = (pcb->pid == foregroundPid);
        
        info->stackPointer = pcb->rsp;
        info->basePointer = ((StackFrame *) pcb->rsp)->rbp;
    }
    return count;
}

pid_t getForegroundPid(){
    return foregroundPid;
}

uint8_t hasForegroundJob(void){
    for(pid_t pid = 0; pid < MAX_PROCESSES; pid++){
        if(isForegroundJob(processes[pid])){
            return 1;
        }
    }
    return 0;
}

void killForegroundJob(void){
    uint8_t inJob[MAX_PROCESSES];
    for(pid_t pid = 0; pid < MAX_PROCESSES; pid++){
        inJob[pid] = isInForegroundJob(getProcess(pid));
    }
    killMarked(inJob);
}

//FUNCIONES PRIVADAS

static uint64_t buildInitialStack(void *stackBase, ProcessEntry entry, uint64_t argc, char ** argv){
    uint64_t stackTop = (uint64_t) stackBase + STACK_SIZE;
    stackTop &= ~0xFULL; //alinear a 16

    StackFrame *frame = (StackFrame *) (stackTop - sizeof(StackFrame));
    memset(frame, 0, sizeof(StackFrame));

    //argumentos para processTrampoline (quedan en registros convencionales)
    frame->rdi = (uint64_t) entry;
    frame->rsi = argc;
    frame->rdx = (uint64_t) argv;

    frame->rip = (uint64_t) processTrampoline;
    frame->cs = KERNEL_CS;
    frame->rflags = INITIAL_RFLAGS;
    frame->rsp = stackTop - 8; //como si se hubiera hecho un call
    frame->ss = KERNEL_SS;

    return (uint64_t) frame;
}

static void processTrampoline(ProcessEntry entry, uint64_t argc, char **argv){
    uint64_t ret = entry(argc, argv);
    exitProcess((int64_t) ret);
}

static pid_t findFreePid(){
    for(pid_t pid = 0; pid < MAX_PROCESSES; pid++){
        if(processes[pid] == NULL){
            return pid;
        }
    }
    return NO_PID;
}

//Lo llama waitPid (o el recolector de zombies)
static void freeProcess(PCB *pcb){
    processes[pcb->pid] = NULL;
    freeArguments(pcb->argc, pcb->argv);
    freeMemory(kernelMemoryManager, pcb->stackBase);
    freeMemory(kernelMemoryManager, pcb);
}

static char **copyArguments(uint64_t argc, char *argv[]){
    char** copy = allocMemory(kernelMemoryManager, (argc+1) * sizeof(char *));
    if(copy == NULL){
        return NULL;
    }

    for(uint64_t i = 0; i < argc; i++){
        uint64_t length = strLength(argv[i]) + 1;
        copy[i] = allocMemory(kernelMemoryManager, length);
        if(copy[i] == NULL){
            freeArguments(i, copy);
            return NULL;
        }
        memcpy(copy[i], argv[i], length);
    }
    copy[argc] = NULL;
    return copy;
}

static void freeArguments(uint64_t argc, char **argv){
    for(uint64_t i = 0; i < argc; i++){
        freeMemory(kernelMemoryManager, argv[i]);
    }
    freeMemory(kernelMemoryManager, argv);
}

static void terminateProcess(PCB *pcb, int64_t returnValue){

    //Si muere el fg el teclado vuelve al padre (o shell)
    if(pcb->pid == foregroundPid){
        PCB *parent = getProcess(pcb->parentPid);
        foregroundPid = (parent != NULL) ? parent->pid : SHELL_PID;
    }

    semRemoveWaiter(pcb);
    semCloseAll(pcb);
    fdCloseAll(pcb);
    pcb->returnValue = returnValue;
    pcb->state = ZOMBIE;
    userFreeAll(pcb);
    orphanChildren(pcb);

    if(pcb->parentPid == NO_PID){
        //Nadie espera al proceso. Si no es el actual, se libera. Si es el actual, lo libera reapOrphanZombies
        if(pcb != getCurrentProcess()){
            freeProcess(pcb);
        }
    }
    else {
        wakeParent(pcb);
    }
}

static void orphanChildren(PCB *pcb){
    for(pid_t pid = 0; pid < MAX_PROCESSES; pid++){
        PCB *child = processes[pid];
        if(child == NULL || child->parentPid != pcb->pid){
            continue;
        }
        child->parentPid = NO_PID;
        if(child->state == ZOMBIE){
            freeProcess(child);
        }
    }
}

static void wakeParent(PCB *child){
    PCB *parent = getProcess(child->parentPid);
    if(parent != NULL && parent->state == BLOCKED && parent->waitingFor == child->pid){
        parent->state = READY;
    }
}

static void reapOrphanZombies(){
    PCB *current = getCurrentProcess();
    for(pid_t pid = 0; pid < MAX_PROCESSES; pid++){
        PCB *pcb = processes[pid];
        if(pcb != NULL && pcb != current && pcb->state == ZOMBIE && pcb->parentPid == NO_PID){
            freeProcess(pcb);
        }
    }
}

static uint8_t isForegroundJob(PCB *pcb){
    return pcb != NULL && pcb->foreground && pcb->state != ZOMBIE && pcb->pid != SHELL_PID && pcb->pid != IDLE_PID;
}

// si es un proceso fg o desciende de uno
static uint8_t isInForegroundJob(PCB *pcb){
    while(pcb != NULL){
        if(isForegroundJob(pcb)){
            return 1;
        }
        pcb = getProcess(pcb->parentPid);
    }
    return 0;
}

static uint8_t isDescendantOf(PCB *pcb, pid_t ancestor){
    while(pcb != NULL){
        if(pcb->pid == ancestor){
            return 1;
        }
        pcb = getProcess(pcb->parentPid);
    }
    return 0;
}

// mata a los marcados, el actual al final porque matarse a si mismo no vuelve
static void killMarked(const uint8_t marked[MAX_PROCESSES]){
    PCB *current = getCurrentProcess();
    uint8_t killCurrent = 0;
    for(pid_t pid = 0; pid < MAX_PROCESSES; pid++){
        if(!marked[pid]){
            continue;
        }
        PCB *pcb = getProcess(pid);
        if(pcb != NULL && pcb->killProtected){
            pcb->pendingKill = 1;
            continue;
        }
        if(getProcess(pid) == current){
            killCurrent = 1;
            continue;
        }
        killSingleProcess(pid);
    }
    if(killCurrent){
        killSingleProcess(current->pid);
    }
}

static int64_t killSingleProcess(pid_t pid){
    PCB *pcb = getProcess(pid);
    if(pcb == NULL || pid == IDLE_PID || pcb->state == ZOMBIE){
        return -1;
    }

    int isCurrent = (pcb == getCurrentProcess());
    terminateProcess(pcb, KILLED_RETURN);

    if(isCurrent){
        yield();
    }
    return 0;
}