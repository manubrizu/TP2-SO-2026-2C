#include <pipe.h>
#include <process.h>
#include <scheduler.h>

typedef struct {

    uint8_t active;
    char buffer[PIPE_SIZE];
    uint64_t readIndex;
    uint64_t writeIndex;
    uint64_t count;
    uint64_t readers;
    uint64_t writers;

} Pipe;

static Pipe pipes[MAX_PIPES];

static Pipe *getPipe(int64_t id);
static void waitForPipe(int64_t id);
static void wakeWaiters(int64_t id);

int64_t pipeCreate(void){
    for(int64_t id = 0; id < MAX_PIPES; id++){
        Pipe *pipe = &pipes[id];
        if(!pipe->active){
            pipe->active = 1;
            pipe->readIndex = 0;
            pipe->writeIndex = 0;
            pipe->count = 0;
            pipe->readers = 0;
            pipe->writers = 0;
            return id;
        }
    }
    return -1;
}

int64_t pipeAddRef(int64_t id, FdType end){
    Pipe *pipe = getPipe(id);
    if(pipe == NULL){
        return -1;
    }

    if(end == FD_PIPE_READ){
        pipe->readers++;
    }
    else if(end == FD_PIPE_WRITE){
        pipe->writers++;
    }
    else{
        return -1;
    }
    return 0;
}

int64_t pipeRelease(int64_t id, FdType end){
    Pipe *pipe = getPipe(id);
    if(pipe == NULL){
        return -1;
    }

    if(end == FD_PIPE_READ && pipe->readers > 0){
        pipe->readers--;
    }
    else if(end == FD_PIPE_WRITE && pipe->writers > 0){
        pipe->writers--;
    }
    else{
        return -1;
    }

    if(pipe->readers == 0 && pipe->writers == 0){
        pipe->active = 0;
        return 0;
    }

    //Sin escritores lectores ven EOF, sin lectores los escritores tienen que fallar
    wakeWaiters(id);
    return 0;
}

int64_t pipeRead(int64_t id, char *buffer, uint64_t count){
    Pipe *pipe = getPipe(id);
    if(pipe == NULL){
        return -1;
    }
    if(count == 0){
        return 0;
    }
    
    while(pipe->count == 0 && pipe->writers > 0){
        waitForPipe(id);
    }

    if(pipe->count == 0){
        return 0; //EOF
    }

    uint64_t read = 0;
    while(read < count && pipe->count > 0){
        buffer[read++] = pipe->buffer[pipe->readIndex];
        pipe->readIndex = (pipe->readIndex + 1) % PIPE_SIZE;
        pipe->count--;
    }

    wakeWaiters(id);    //hay lugar para escritores bloqueados
    return (int64_t) read;
}

int64_t pipeWrite(int64_t id, const char *buffer, uint64_t count){
    Pipe *pipe = getPipe(id);
    if(pipe == NULL){
        return -1;
    }

    uint64_t written = 0;
    while(written < count){
        while(pipe->count == PIPE_SIZE && pipe->readers > 0){
            waitForPipe(id);
        }

        if(pipe->readers == 0){
            return (written > 0) ? (int64_t) written : -1;
        }

        while(written < count && pipe->count < PIPE_SIZE){
            pipe->buffer[pipe->writeIndex] = buffer[written++];
            pipe->writeIndex = (pipe->writeIndex + 1) % PIPE_SIZE;
            pipe->count++;
        }

        wakeWaiters(id); //datos para lectores bloqueados
    }
    return (int64_t) written;
}

//PRIVADAS

static Pipe *getPipe(int64_t id){
    if(id < 0 || id >= MAX_PIPES || !pipes[id].active){
        return NULL;
    }
    return &pipes[id];
}


//Bloquea proceso actual hasta que alguien despierte a los que esperan el pipe
//El que llama tiene que volver a chequear la condicion (unblock espurio)
static void waitForPipe(int64_t id){
    PCB *self = getCurrentProcess();
    self->waitingPipe = id;
    self->state = BLOCKED;
    yield();
    self->waitingPipe = NO_PIPE;
}

static void wakeWaiters(int64_t id){
    for(pid_t pid = 0; pid < MAX_PROCESSES; pid++){
        PCB *pcb = getProcess(pid);
        if(pcb != NULL && pcb->state == BLOCKED && pcb->waitingPipe == id){
            pcb->state = READY;
        }
    }
}