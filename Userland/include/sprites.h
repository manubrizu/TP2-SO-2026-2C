#ifndef SPRITES_H
#define SPRITES_H

#include <stdint.h>

#define GHOST_W 20
#define GHOST_H 20
#define PACMAN_WIDTH 20
#define PACMAN_HEIGHT 20
#define PACMAN_ANIM_DIRECTIONS 4
#define PACMAN_ANIM_FRAMES 3
#define WALL_TILE_SIZE 20
#define FRUIT_TILE_SIZE 20

extern const uint8_t ghostSprite[GHOST_H][GHOST_W];
extern const uint8_t frightenedGhostSprite[GHOST_H][GHOST_W];
extern const uint8_t pacmanRightOpen[PACMAN_HEIGHT][PACMAN_WIDTH];
extern const uint8_t pacmanRightHalfOpen[PACMAN_HEIGHT][PACMAN_WIDTH];
extern const uint8_t pacmanClosed[PACMAN_HEIGHT][PACMAN_WIDTH];
extern const uint8_t pacmanLeftOpen[PACMAN_HEIGHT][PACMAN_WIDTH];
extern const uint8_t pacmanLeftHalfOpen[PACMAN_HEIGHT][PACMAN_WIDTH];
extern const uint8_t pacmanUpOpen[PACMAN_HEIGHT][PACMAN_WIDTH];
extern const uint8_t pacmanUpHalfOpen[PACMAN_HEIGHT][PACMAN_WIDTH];
extern const uint8_t pacmanDownOpen[PACMAN_HEIGHT][PACMAN_WIDTH];
extern const uint8_t pacmanDownHalfOpen[PACMAN_HEIGHT][PACMAN_WIDTH];
extern const uint8_t (*pacmanAnimations[PACMAN_ANIM_DIRECTIONS][PACMAN_ANIM_FRAMES])[PACMAN_WIDTH];
extern const uint8_t wallHorizontalSprite[WALL_TILE_SIZE][WALL_TILE_SIZE];
extern const uint8_t wallVerticalSprite[WALL_TILE_SIZE][WALL_TILE_SIZE];
extern const uint8_t wallCornerTLSprite[WALL_TILE_SIZE][WALL_TILE_SIZE];
extern const uint8_t wallCornerTRSprite[WALL_TILE_SIZE][WALL_TILE_SIZE];
extern const uint8_t wallCornerBLSprite[WALL_TILE_SIZE][WALL_TILE_SIZE];
extern const uint8_t wallCornerBRSprite[WALL_TILE_SIZE][WALL_TILE_SIZE];
extern const uint8_t dotTile[WALL_TILE_SIZE][WALL_TILE_SIZE];
extern const uint8_t bigDotTile[WALL_TILE_SIZE][WALL_TILE_SIZE];
extern const uint8_t cherryFruit[FRUIT_TILE_SIZE][FRUIT_TILE_SIZE];

#endif