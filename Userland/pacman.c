#include <pacman.h>

void initPacman(Pacman *p) {
    p->x = 410;
    p->y = 448;
    p->currentDir = DIR_RIGHT;
    p->desiredDir = DIR_RIGHT;
    p->moving = 1;
}

void updatePacman(Pacman *p) {
    tryTurnAtGrid(
        &p->x,
        &p->y,
        &p->currentDir,
        p->desiredDir,
        TURN_CHECK_DISTANCE
    );

    if (!canMove(p->x, p->y, p->currentDir, PACMAN_SPEED)) {
        p->moving = 0;
        return;
    }

    p->moving = 1;

    moveInDirection(&p->x, &p->y, p->currentDir, PACMAN_SPEED);
}