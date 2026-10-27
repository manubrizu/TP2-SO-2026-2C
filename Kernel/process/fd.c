#include <fd.h>
#include <process.h>
#include <keyboard.h>
#include <terminal.h>

static FileDescriptor *getFd(PCB *pcb, uint64_t fd);
static int64_t readFromTerminal(PCB *pcb, char *buffer, uint64_t count);
static int64_t writeToTerminal(const char *buffer, uint64_t count);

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
        //sumasr extremos de pipes si es el caso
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
        
        //case FD_PIPE_READ:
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
        
        //case FD_PIPE_WRITE
        default:
            return -1; //fd de lectura
    }
}

int64_t fdClose(PCB *pcb, uint64_t fd){
    FileDescriptor *entry = getFd(pcb, fd);
    if(entry == NULL){
        return -1;
    }

    // paso 2: si es un extremo de pipe, restar la referencia (pipeRelease)
    entry->type = FD_CLOSED;
    entry->pipeId = NO_PIPE;
    return 0;
}

void fdCloseAll(PCB *pcb){
    for(uint64_t fd = 0; fd < MAX_FDS; fd++){
        fdClose(pcb, fd); //si ya esta cerrado devuelve -1 y no hace nada
    }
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