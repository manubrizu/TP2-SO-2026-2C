#ifndef FD_H
#define FD_H

#include <stdint.h>

#define MAX_FDS 8
#define STDIN   0
#define STDOUT  1
#define STDERR  2

#define NO_PIPE (-1)

typedef enum {
    FD_CLOSED = 0,
    FD_TERMINAL_READ,
    FD_TERMINAL_WRITE,
    FD_PIPE_READ,
    FD_PIPE_WRITE
} FdType;

typedef struct {
    FdType type;
    int64_t pipeId; //NO_PIPE si no es un extremo de pipe
} FileDescriptor;

struct PCB;

//0, 1 y 2 apuntan a la terminal y resto cerrados
void fdInitDefault(struct PCB *pcb);

//Hijo hereda STDIN, STDOUT y STDERR del padre 
void fdInherit(struct PCB *child, const struct PCB *parent);

int64_t fdRead(struct PCB *pcb, uint64_t fd, char *buffer, uint64_t count);
int64_t fdWrite(struct PCB *pcb, uint64_t fd, const char *buffer, uint64_t count);

int64_t fdClose(struct PCB *pcb, uint64_t fd);

void fdCloseAll(struct PCB *pcb);

int64_t fdPipe(struct PCB *pcb, uint64_t fds[2]);

uint8_t fdIsReadable(struct PCB *pcb, uint64_t fd);
uint8_t fdIsWritable(struct PCB *pcb, uint64_t fd);

int64_t fdDuplicate(struct PCB *from, uint64_t fromFd, struct PCB *to, uint64_t toFd);

int64_t fdOpenNamedPipe(struct PCB *pcb, const char *name, FdType end);

#endif