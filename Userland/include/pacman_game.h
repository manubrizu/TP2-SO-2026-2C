#ifndef PACMAN_GAME_H
#define PACMAN_GAME_H

#include <game_input.h>
#include <types.h>
#include <pacman.h>
#include <map.h>
#include <colors.h>
#include <sprites.h>
#include <syscalls.h>
#include <stdio.h>
#include <render.h>
#include <clock.h>
#include <ghosts.h>
#include <music.h>
#include <movement.h>
#include <point_system.h>
#include <stdint.h>

#define FRUIT_SCORE 100
#define MAX_POINT_SCORE 2780
#define GHOST_SCORE 200
#define GHOST_COUNT 3
#define INITIAL_HIGH_SCORE 10000
#define FRUIT_APPEAR_SCORE 700
#define FRIGHTENED_DURATION 7
#define FRAME_MS 33

typedef enum {
    GAME_MODE_SINGLE_PLAYER,
    GAME_MODE_TWO_PLAYERS
} GameMode;

void pacmanMenu(void);
void startPacmanGame(GameMode mode);

#endif