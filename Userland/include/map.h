#ifndef MAP_H
#define MAP_H

#include <stdint.h>
#include <sprites.h>
#include <syscalls.h>
#include <colors.h>

#define MAP_WIDTH 28
#define MAP_HEIGHT 32
#define TILE_SIZE 20
#define MAP_OFFSET_X 232
#define MAP_OFFSET_Y 88
#define TILE_EMPTY 0

extern const uint8_t mapDesign[MAP_HEIGHT][MAP_WIDTH];
extern const uint8_t initialDots[MAP_HEIGHT][MAP_WIDTH] ;

extern const uint8_t *wallTileSprites[7];
extern const uint8_t *dotSprites[3];

void drawMapTile(uint32_t tileX, uint32_t tileY);
void drawMap();
int mapIsWallAtPixel(int x, int y);

#endif