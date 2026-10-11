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

#endif