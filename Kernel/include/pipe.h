#ifndef PIPE_H
#define PIPE_H

#include <fd.h>
#include <stdint.h>

#define MAX_PIPES 32
#define PIPE_SIZE 1024
#define MAX_PIPE_NAME 32

// Devuelve id de un pipe nuevo sin extremos abiertos o -1 si la tabla esta llena
int64_t pipeCreate(void);

int64_t pipeAddRef(int64_t id, FdType end);

// Cierra un extremo. Si no hay extremos abiertos cierra el pipe
int64_t pipeRelease(int64_t id, FdType end);

// read devuelve 0 (EOF) si pipe esta vacio
int64_t pipeRead(int64_t id, char *buffer, uint64_t count);

// write devuelve -1 si no quedan lectores
int64_t pipeWrite(int64_t id, const char *buffer, uint64_t count);

int64_t pipeOpenNamed(const char *name);

// Bloquea hasta que haya alguien en el extremo opuesto
void pipeWaitCounterpart(int64_t id, FdType end);

#endif