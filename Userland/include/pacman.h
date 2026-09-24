#ifndef PACMAN_H
#define PACMAN_H

#include <types.h>
#include <movement.h>
#include <map.h>

#define PACMAN_WIDTH 20
#define PACMAN_HEIGHT 20
#define PACMAN_SPEED 2

void initPacman(Pacman *p);
void updatePacman(Pacman *p);

#endif