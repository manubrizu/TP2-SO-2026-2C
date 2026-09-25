#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <libString.h>

#define MAX_COMMAND_LENGTH 128
#define PROMPT "user@kernel:~$ "
#define CMD_SIZE (sizeof(commands) / sizeof(commands[0]))

typedef void (*commandFunction)(void);

typedef struct {
    const char * name;
    commandFunction function;
} CMD;

void shellStart(void);

#endif