// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <fd.h>
#include <pipe.h>
#include <process.h>
#include <keyboard.h>
#include <terminal.h>

static FileDescriptor *getFd(PCB *pcb, uint64_t fd);
static int64_t readFromTerminal(PCB *pcb, char *buffer, uint64_t count);
static int64_t writeToTerminal(const char *buffer, uint64_t count);
static int64_t findFreeFd(PCB *pcb, uint64_t from);
static uint8_t isPipe(FdType type);

void fdInitDefault(PCB *pcb){
    for(uint64_t i = 0; i < MAX_FDS; i++){
        pcb->fds[i].type = FD_CLOSED;
        pcb->fds[i].pipeId = NO_PIPE;
    }
    pcb->fds[STDIN].type = FD_TERMINAL_READ;
    pcb->fds[STDOUT].type = FD_TERMINAL_WRITE;
    pcb->fds[STDERR].type = FD_TERMINAL_WRITE;
}

void fdInherit(PCB *child, const PCB *parent){
    fdInitDefault(child);
    if(parent == NULL){
        return;
    }

    for(uint64_t fd = STDIN; fd <= STDERR; fd++){
        child->fds[fd] = parent->fds[fd];
        if(isPipe(child->fds[fd].type)){
            pipeAddRef(child->fds[fd].pipeId, child->fds[fd].type);
        }
    }
}

int64_t fdRead(PCB *pcb, uint64_t fd, char *buffer, uint64_t count){
    FileDescriptor *entry = getFd(pcb, fd);
    if(entry == NULL || buffer == NULL){
        return -1;
    }

    switch(entry->type){
        case FD_TERMINAL_READ:
            return readFromTerminal(pcb, buffer, count);
        
        case FD_PIPE_READ:
            return pipeRead(entry->pipeId, buffer, count);

        default:
            return -1; //fd de escritura
    }
}

int64_t fdWrite(PCB *pcb, uint64_t fd, const char *buffer, uint64_t count){
    FileDescriptor *entry = getFd(pcb, fd);
    if(entry == NULL || buffer == NULL){
        return -1;
    }

    switch(entry->type){
        case FD_TERMINAL_WRITE:
            return writeToTerminal(buffer, count);
        
        case FD_PIPE_WRITE:
            return pipeWrite(entry->pipeId, buffer, count);

        default:
            return -1; //fd de lectura
    }
}

int64_t fdClose(PCB *pcb, uint64_t fd){
    FileDescriptor *entry = getFd(pcb, fd);
    if(entry == NULL){
        return -1;
    }

    if(isPipe(entry->type)){
        pipeRelease(entry->pipeId, entry->type);
    }
    entry->type = FD_CLOSED;
    entry->pipeId = NO_PIPE;
    return 0;
}

void fdCloseAll(PCB *pcb){
    for(uint64_t fd = 0; fd < MAX_FDS; fd++){
        fdClose(pcb, fd); //si ya esta cerrado devuelve -1 y no hace nada
    }
}

int64_t fdPipe(PCB *pcb, uint64_t fds[2]){
    if(pcb == NULL || fds == NULL){
        return -1;
    }

    int64_t readFd = findFreeFd(pcb, 0);
    if(readFd == -1){
        return -1;
    }

    int64_t writeFd = findFreeFd(pcb, readFd + 1);
    if(writeFd == -1){
        return -1;
    }

    int64_t id = pipeCreate();
    if(id == -1){
        return -1;
    }

    pcb->fds[readFd].type = FD_PIPE_READ;
    pcb->fds[readFd].pipeId = id;
    pipeAddRef(id, FD_PIPE_READ);

    pcb->fds[writeFd].type = FD_PIPE_WRITE;
    pcb->fds[writeFd].pipeId = id;
    pipeAddRef(id, FD_PIPE_WRITE);

    fds[0] = (uint64_t) readFd;
    fds[1] = (uint64_t) writeFd;
    return 0;
}

uint8_t fdIsReadable(PCB *pcb, uint64_t fd){
    FileDescriptor *entry = getFd(pcb, fd);
    return entry != NULL && (entry->type == FD_PIPE_READ || entry->type == FD_TERMINAL_READ);
}

uint8_t fdIsWritable(PCB *pcb, uint64_t fd){
    FileDescriptor *entry = getFd(pcb, fd);
    return entry != NULL && (entry->type == FD_PIPE_WRITE || entry->type == FD_TERMINAL_WRITE);
}

int64_t fdDuplicate(PCB *from, uint64_t fromFd, PCB *to, uint64_t toFd){
    FileDescriptor *source = getFd(from, fromFd);
    if(source == NULL || to == NULL || toFd >= MAX_FDS){
        return -1;
    }

    FileDescriptor copy = *source;

    //primero se agrega y despues se cierra por si el fd del hijo ya apuntaba y era el unico
    if(isPipe(copy.type)){
        pipeAddRef(copy.pipeId, copy.type);
    }
    fdClose(to, toFd);
    to->fds[toFd] = copy;
    return 0;
}

int64_t fdOpenNamedPipe(PCB *pcb, const char *name, FdType end){
    if(name == NULL || name[0] == 0 || (end != FD_PIPE_READ && end != FD_PIPE_WRITE)){
        return -1;
    }   
    int64_t fd = findFreeFd(pcb, 0);
    if(fd == -1){
        return -1;
    }
    int64_t id = pipeOpenNamed(name);
    if(id == -1){
        return -1;
    }

    pcb->fds[fd].type = end;
    pcb->fds[fd].pipeId = id;
    pipeAddRef(id, end);
    pipeWaitCounterpart(id, end);
    return fd;
}

//FUNCIONES PRIVADAS

static FileDescriptor *getFd(PCB *pcb, uint64_t fd){
    if(pcb == NULL || fd >= MAX_FDS || pcb->fds[fd].type == FD_CLOSED){
        return NULL;
    }
    return &pcb->fds[fd];
}

//Solo proceso en fg lee del teclado, el resto recibe EOF
static int64_t readFromTerminal(PCB *pcb, char *buffer, uint64_t count){
    if(count == 0 || pcb->pid != getForegroundPid()){
        return 0;
    }

    char c = keyboardRead();
    while(c == KEYBOARD_EOF_MARKER && pcb->pid == SHELL_PID){ // la shell ignora EOF viejo
        c = keyboardRead(); // cuando el buffer esta vacio bloquea al proceso, no es espera activa
    }
    if(c == KEYBOARD_EOF_MARKER){
        return 0;
    }

    buffer[0] = c;
    return 1;
}

static int64_t writeToTerminal(const char *buffer, uint64_t count){
    for(uint64_t i = 0; i < count; i++){
        terminalPutChar(buffer[i]);
    }
    return (int64_t) count;
}

static int64_t findFreeFd(PCB *pcb, uint64_t from){
    for(uint64_t fd = from; fd < MAX_FDS; fd++){
        if(pcb->fds[fd].type == FD_CLOSED){
            return (int64_t) fd;
        }
    }
    return -1;
}

static uint8_t isPipe(FdType type){
    return type == FD_PIPE_READ || type == FD_PIPE_WRITE;
}