#ifndef PROGRAMS_H
#define PROGRAMS_H

#include <syscalls.h>
#include <stddef.h>

typedef enum {
    PROGRAM_COMMAND,    //se lista en help
    PROGRAM_TEST,       //se lista en help
    PROGRAM_HIDDEN
} ProgramCategory;

typedef struct {
    const char *name;
    ProcessEntry entry;
    ProgramCategory category;
    const char *description;
} Program;

const Program *findProgram(const char *name);

const Program *getPrograms(uint64_t *count);

//Programas de Userland
uint64_t help(uint64_t argc, char *argv[]);
uint64_t clear(uint64_t argc, char *argv[]);
uint64_t mem(uint64_t argc, char *argv[]);
uint64_t ps(uint64_t argc, char *argv[]);
uint64_t loop(uint64_t argc, char *argv[]);
uint64_t kill(uint64_t argc, char *argv[]);
uint64_t killtree(uint64_t argc, char *argv[]);
uint64_t nice(uint64_t argc, char *argv[]);
uint64_t block(uint64_t argc, char *argv[]);
uint64_t divzero(uint64_t argc, char *argv[]);
uint64_t invalidopcode(uint64_t argc, char *argv[]);
uint64_t mvar(uint64_t argc, char *argv[]);
uint64_t cat(uint64_t argc, char *argv[]);
uint64_t wc(uint64_t argc, char *argv[]);
uint64_t filter(uint64_t argc, char *argv[]);
uint64_t pipetest(uint64_t argc, char *argv[]);
uint64_t pipe_writer(uint64_t argc, char *argv[]);
uint64_t pipe_reader(uint64_t argc, char *argv[]);

#endif