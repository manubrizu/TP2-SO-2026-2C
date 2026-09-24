#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <libString.h>
#include <clock.h>
#include <registers.h>
#include <font.h>
#include <cracker.h>
#include <pacman_game.h>

#define MAX_COMMAND_LENGTH 128
#define PROMPT "user@kernel:~$ "
#define CMD_SIZE (sizeof(commands) / sizeof(commands[0]))

typedef void (*commandFunction)(void);

typedef struct {
    const char* name;
    commandFunction function;
} CMD ;

void shellStart();

#endif