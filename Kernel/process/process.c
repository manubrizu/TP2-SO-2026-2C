#include <lib.h>
#include <MemoryManager.h>
#include <process.h>
#include <scheduler.h>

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

static char **copyArguments(uint64_t argc, char *argv[]);
static void freeArguments(uint64_t argc, char **argv);
static uint64_t buildInitialStack(void * stackBase, ProcessEntry entry, uint64_t argc, char **argv);
static void processTrampoline(ProcessEntry entry, uint64_t argc, char **argv);
static pid_t findFreePid();
static void freeProcess(PCB *pcb);

void initProcesses(){
    for(int i = 0; i < MAX_PROCESSES; i++){
        processes[i] = NULL;
    }
}

pid_t createProcess(ProcessEntry entry, uint64_t argc, char **argv, const char * name, uint8_t priority, uint8_t foreground){
    if(entry == NULL || priority > HIGHEST_PRIORITY){
        return NO_PID;
    }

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
    pcb->waitingForChildren = 0;
    pcb->rsp = buildInitialStack(pcb->stackBase, entry, argc, pcb->argv);

    processes[pid] = pcb;
    //schedulerAdd(pcb); //TODO: scheduler

    return pid;
}

void exitProcess(int64_t returnValue){
    PCB *current = getCurrentProcess();

    current->returnValue = returnValue;
    current->state = ZOMBIE;

    //La liberacion de memoria la hace el padre al hacer waitPid

    //TODO: desbloquear al padre si esta esperando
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