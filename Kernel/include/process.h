#ifndef PROCESS_H
#define PROCESS_H

#include <stdint.h>
#include <stddef.h>
#include <fd.h>

#define STACK_SIZE (4096 * 2) 
#define MAX_NAME_LENGTH 32 //puede cambiar
#define MAX_PROCESSES 64 //tambien puede cambiar

#define LOWEST_PRIORITY 0  //variables
#define DEFAULT_PRIORITY 1
#define HIGHEST_PRIORITY 2

#define NO_PID (-1)
#define IDLE_PID    0
#define SHELL_PID   1
#define KILLED_RETURN (-1)
#define INHERIT_FD  (-1)

typedef int64_t pid_t;

// Firma de todo proceso (la misma que usan los tests de la cátedra)
typedef uint64_t (*ProcessEntry)(uint64_t argc, char *argv[]);

typedef enum {
    RUNNING,
    READY,
    BLOCKED,
    ZOMBIE
} ProcessState;

//Opciones de sys_create_process. fds del proceso que crea, INHERIT_FD hereda el suyo
typedef struct {
    uint64_t foreground;
    int64_t stdinFd;
    int64_t stdoutFd;
} ProcessIO;

typedef struct PCB{

    pid_t pid;
    pid_t parentPid;
    char name[MAX_NAME_LENGTH];

    ProcessState state;
    uint8_t priority;
    uint8_t foreground;

    void *stackBase; //lo que devuelve el alloc del memory manager para despues liberarlo
    uint64_t rsp;

    uint64_t argc;
    char **argv;

    int64_t returnValue;
    pid_t waitingFor;

    int64_t waitingSemaphore;   //índice del semáforo, -1 si no corresponde
    int8_t waitSemaphoreResult; //0: pendiente, 1: concedido, -1: cancelado

    struct UserAllocation *allocations;

    FileDescriptor fds[MAX_FDS];
    int64_t waitingPipe;

    uint8_t manuallyBlocked;

    uint8_t killProtected;
    uint8_t pendingKill;
} PCB;

//Snapshot para el ps
typedef struct ProcessInfo {

    pid_t pid;
    pid_t parentPid;
    char name[MAX_NAME_LENGTH];
    ProcessState state;
    uint8_t priority;
    uint8_t foreground;
    uint64_t stackPointer;
    uint64_t basePointer;

} ProcessInfo;

void initProcesses();

pid_t createProcess(ProcessEntry entry, uint64_t argc, char *argv[], const char *name, uint8_t priority, uint8_t foreground);

//La usa la syscall, que crea el proceso y redirige stdin/stdout (NULL bg, hereda)
pid_t createProcessWithIO(ProcessEntry entry, uint64_t argc, char *argv[], const char * name, const ProcessIO *io);

void exitProcess(int64_t returnValue);

pid_t getPid();

PCB *getProcess(pid_t pid);


int64_t killProcess(pid_t pid);
int64_t killProcessImmediate(pid_t pid);
int64_t killProcessTree(pid_t pid);
int64_t blockProcess(pid_t pid);
int64_t unblockProcess(pid_t pid);
int64_t setPriority(pid_t pid, uint8_t priority);
void waitChildren();
int64_t waitPid(pid_t pid);
uint64_t getProcessList(ProcessInfo *buffer, uint64_t maxCount);

//Libera hijo zombie cualquiera sin bloquear
pid_t reapZombieChild();

pid_t getForegroundPid();

uint8_t hasForegroundJob(void);
void killForegroundJob(void);

#endif