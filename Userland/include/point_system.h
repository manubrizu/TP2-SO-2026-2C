#ifndef POINT_SYSTEM_H
#define POINT_SYSTEM_H

#include <stdint.h>
#include <types.h>
#include <map.h>
#include <syscalls.h>
#include <movement.h>
#include <colors.h>
#include <music.h>

#define SMALL_DOT_SCORE 10
#define BIG_DOT_SCORE 50
#define FRUIT_SPAWN_X 500
#define FRUIT_SPAWN_Y 450

int eatDotIfPresent(
    Pacman *pacman,
    uint8_t remainingDots[MAP_HEIGHT][MAP_WIDTH],
    uint32_t *pointScore
);

int checkVictory(uint8_t remainingDots[MAP_HEIGHT][MAP_WIDTH]);
int check_collisions(Pacman *pacman, Fruit * fruit);
void initFruit(Fruit *fruit);

#endif