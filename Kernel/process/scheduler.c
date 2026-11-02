// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <scheduler.h>
#include <interrupts.h>

static PCB *current = NULL;
static PCB *idleProcess = NULL;
static uint64_t quantumLeft = 0;

static uint64_t idle(uint64_t argc, char *argv[]);
static PCB *pickNext();

void initScheduler(void) {
    current = NULL;
    quantumLeft = 0;
    pid_t idlePid = createProcess(idle, 0, NULL, "idle", LOWEST_PRIORITY, 0);
    idleProcess = getProcess(idlePid);
}

PCB *getCurrentProcess(void) {
    return current;
}

uint64_t schedule(uint64_t currentRsp) {
    if(current != NULL){
        current->rsp = currentRsp;

        if(current->state == RUNNING){
            if(quantumLeft > 0){
                quantumLeft--;
            }
            if(quantumLeft > 0){
                return currentRsp;
            }
            current->state = READY;
        }
    }

    current = pickNext();
    current->state = RUNNING;
    quantumLeft = current->priority + 1;
    return current->rsp;
}

void yield(void) {
    quantumLeft = 0;
    _forceSwitch();
}

//FUNCIONES PRIVADAS

static uint64_t idle(uint64_t argc, char * argv[]){
    (void) argc;
    (void) argv;
    while(1){
        _hlt();
    }
    return 0;
}

static PCB *pickNext(){
    pid_t start = (current == NULL) ? 0 : current->pid;
    
    for(int i = 1; i <= MAX_PROCESSES; i++){
        PCB *candidate = getProcess((start + i) % MAX_PROCESSES);
        if(candidate != NULL && candidate != idleProcess && candidate->state == READY){
            return candidate;
        }
    }
    return idleProcess;
}