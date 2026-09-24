#ifndef GAME_INPUT_H
#define GAME_INPUT_H

#include <types.h>
#include <syscalls.h>

typedef struct {
    Direction pacmanDir;
    Direction ghostDir;
    int quit;
} GameInput;

GameInput readGameInput(void);

#endif