#ifndef SPRITES_H
#define SPRITES_H

#include <stdint.h>

#define GHOST_W 40
#define GHOST_H 40

#define PACMAN_WIDTH 20
#define PACMAN_HEIGHT 20

#define WALL_TILE_SIZE 20

extern const uint8_t ghostSprite[GHOST_H][GHOST_W];
extern const uint8_t pacmanSprite[PACMAN_HEIGHT][PACMAN_WIDTH];

extern const uint8_t wallHorizontalSprite[WALL_TILE_SIZE][WALL_TILE_SIZE];
extern const uint8_t wallVerticalSprite[WALL_TILE_SIZE][WALL_TILE_SIZE];

extern const uint8_t wallCornerTLSprite[WALL_TILE_SIZE][WALL_TILE_SIZE];
extern const uint8_t wallCornerTRSprite[WALL_TILE_SIZE][WALL_TILE_SIZE];
extern const uint8_t wallCornerBLSprite[WALL_TILE_SIZE][WALL_TILE_SIZE];
extern const uint8_t wallCornerBRSprite[WALL_TILE_SIZE][WALL_TILE_SIZE];

#endif