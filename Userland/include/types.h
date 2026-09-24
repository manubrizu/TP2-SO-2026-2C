#ifndef TYPES_H
#define TYPES_H


typedef enum {
    DIR_NONE,
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

typedef struct {
    int x;
    int y;
    Direction currentDir;
    Direction desiredDir;
    int moving;
} Pacman;

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    int x;
    int y;
    int active;
} Fruit;

static const int escapeRoute[][2] = {
    {13, 15}, // Paso 0: Inicio dentro de la caja
    {13, 12}, // Paso 1: Sube saliendo de la caja (casillero '0')
    {15, 12},
    {15, 9},
    {18, 9},
    {18, 6},
    {26, 6}
};
#endif