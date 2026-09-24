#ifndef GHOSTS_H
#define GHOSTS_H

#include <stdint.h>
#include <types.h>
#include <sprites.h>
#include <colors.h>
#include <libString.h>
#include <movement.h>
#include <map.h>

#define GHOST_SPAWN_TILE_X 13 
#define GHOST_SPAWN_TILE_Y 15
#define GHOST_SPAWN_X (MAP_OFFSET_X + GHOST_SPAWN_TILE_X * TILE_SIZE)
#define GHOST_SPAWN_Y (MAP_OFFSET_Y + GHOST_SPAWN_TILE_Y * TILE_SIZE)
#define ROUTE_STEPS (sizeof(escapeRoute) / sizeof(escapeRoute[0]))

typedef enum {
    GHOST_BLINKY,
    GHOST_PINKY,
    GHOST_INKY
} GhostType;

typedef enum {
    GHOST_CHASE,      
    GHOST_FRIGHTENED   
} GhostMode;

typedef enum {
    GHOST_CONTROL_AI,
    GHOST_CONTROL_PLAYER
} GhostControlType;

typedef struct {
    int x;
    int y;
    Direction currentDir;
    Direction previousDir;
    Direction desiredDir;
    GhostMode mode;
    const uint32_t *colorPalette;
    int speed;
    int hasReachCorner;
    int releaseWaitTime;
    GhostType type;
    GhostControlType controlType;
} Ghost;

void setGhostFrightened(Ghost *g);
void setGhostChase(Ghost *g);
void resetGhost(Ghost *g);
void setAllGhostsFrightened(Ghost ghosts[], int ghostCount);
void setAllGhostsChase(Ghost ghosts[], int ghostCount);
Position getBlinkyTarget(Pacman *pacman);
Position getPinkyTarget(Pacman *pacman);
Position getInkyTarget(Pacman *pacman, Ghost *blinky);
Position getGhostTarget(Ghost *ghost, Pacman *pacman, Ghost *blinky);
void getOutOfBox(Ghost *g);
Direction oppositeDirection(Direction dir);
void updateGhost(Ghost *ghost, Pacman *pacman, Ghost *blinky);
void updatePlayerGhost(Ghost *g, Direction inputDir);
void updateAllGhosts(Ghost ghosts[],int ghostCount, Pacman *pacman, Direction playerGhostInput);
void initGhosts(Ghost ghosts[]);

#endif