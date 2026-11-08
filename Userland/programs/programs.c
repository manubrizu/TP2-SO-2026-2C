// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <programs.h>
#include <libString.h>
#include "test_util.h"

//Firmas tests de la catedra
uint64_t test_mm(uint64_t argc, char *argv[]);
int64_t test_processes(uint64_t argc, char *argv[]);
uint64_t test_prio(uint64_t argc, char *argv[]);
uint64_t test_sync(uint64_t argc, char *argv[]);
uint64_t my_process_inc(uint64_t argc, char *argv[]);
void zero_to_max();

//wrappers para funciones que no tienen firma de proceso
static uint64_t testProcEntry(uint64_t argc, char *argv[]){
    return (uint64_t) test_processes(argc, argv);
}

static uint64_t endlessLoopEntry(uint64_t argc, char *argv[]){
    endless_loop();
    return 0;
}

static uint64_t zeroToMaxEntry(uint64_t argc, char *argv[]){
    zero_to_max();
    return 0;
}

static const Program programs[] = {
    { "help",           help,               PROGRAM_COMMAND,    "help" },
    { "clear",          clear,              PROGRAM_COMMAND,    "clear" },
    { "mem",            mem,                PROGRAM_COMMAND,    "mem" },
    { "ps",             ps,                 PROGRAM_COMMAND,    "ps" },
    { "loop",           loop,               PROGRAM_COMMAND,    "loop [segundos]" },
    { "kill",           kill,               PROGRAM_COMMAND,    "kill <pid>" },
    { "killtree",       killtree,           PROGRAM_COMMAND,    "killtree <pid>" },
    { "nice",           nice,               PROGRAM_COMMAND,    "nice <pid> <0-2>" },
    { "block",          block,              PROGRAM_COMMAND,    "block <pid>" },
    { "cat",            cat,                PROGRAM_COMMAND,    "cat" },
    { "wc",             wc,                 PROGRAM_COMMAND,    "wc" },
    { "filter",         filter,             PROGRAM_COMMAND,    "filter" },
    { "mvar",           mvar,               PROGRAM_COMMAND,    "mvar <escritores> <lectores>" },
    { "divzero",        divzero,            PROGRAM_COMMAND,    "divzero" },
    { "invalidopcode",  invalidopcode,      PROGRAM_COMMAND,    "invalidopcode" },
    { "test_pipe",      pipetest,           PROGRAM_COMMAND,    "test_pipe"},
    { "pipe_writer",    pipe_writer,        PROGRAM_COMMAND,    "pipe_writer <nombre> <texto> [veces]" },
    { "pipe_reader",    pipe_reader,        PROGRAM_COMMAND,    "pipe_reader <nombre>" },


    { "test_mm",        test_mm,            PROGRAM_TEST,       "test_mm <max_memory>" },
    { "test_proc",      testProcEntry,      PROGRAM_TEST,       "test_proc <max_processes>" },
    { "test_prio",      test_prio,          PROGRAM_TEST,       "test_prio <max_value>" },
    { "test_sync",      test_sync,          PROGRAM_TEST,       "test_sync <n> <use_sem>" },
    
    { "endless_loop",   endlessLoopEntry,   PROGRAM_HIDDEN,     NULL },
    { "zero_to_max",    zeroToMaxEntry,     PROGRAM_HIDDEN,     NULL },
    { "my_process_inc", my_process_inc,     PROGRAM_HIDDEN,     NULL },
};

#define PROGRAMS_COUNT (sizeof(programs) / sizeof(programs[0]))

const Program *findProgram(const char *name){
    for(uint64_t i = 0; i < PROGRAMS_COUNT; i++){
        if(strcmp(name, programs[i].name) == 0){
            return &programs[i];
        }
    }
    return NULL;
}

const Program *getPrograms(uint64_t *count){
    *count = PROGRAMS_COUNT;
    return programs;
}