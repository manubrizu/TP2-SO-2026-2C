#ifndef MOVEMENT_H
#define MOVEMENT_H

#include <stdint.h>
#include <types.h>
#include <map.h>

#define PACMAN_HITBOX_MARGIN 2
#define TURN_CHECK_DISTANCE (TILE_SIZE / 2)

int canMove(int x, int y, Direction dir, int speed);
int tryTurnAtGrid(int *x, int *y, Direction *currentDir, Direction desiredDir, int speed);
void moveInDirection(int *x, int *y, Direction dir, int speed);
int snapToGridWithOffset(int value, int offset);
int isOppositeDirection(Direction a, Direction b);
int hitboxOverlap(uint32_t x1, uint32_t y1, uint32_t w1, uint32_t h1, uint32_t x2, uint32_t y2, uint32_t w2, uint32_t h2);

#endif