#include <ghosts.h>
#include <render.h>

static int isOppositeDir(Direction a, Direction b);
static Direction calculateNextGhostDir(Ghost *g, int targetX, int targetY);

void setGhostFrightened(Ghost *g) {
    g->mode = GHOST_FRIGHTENED;
}

void setGhostChase(Ghost *g) {
    g->mode = GHOST_CHASE;
}

void resetGhost(Ghost *g) {
    g->x = GHOST_SPAWN_X;
    g->y = GHOST_SPAWN_Y;

    g->currentDir = DIR_UP;
    g->previousDir = DIR_NONE;
    g->desiredDir = DIR_NONE;

    g->hasReachCorner = 0;

    setGhostChase(g);
    drawGhost(g);
}

void setAllGhostsFrightened(Ghost ghosts[], int ghostCount) {
    for (int i = 0; i < ghostCount; i++) {
        setGhostFrightened(&ghosts[i]);
    }
}

void setAllGhostsChase(Ghost ghosts[], int ghostCount) {
    for (int i = 0; i < ghostCount; i++) {
        setGhostChase(&ghosts[i]);
    }
}

Position getBlinkyTarget(Pacman *pacman) {
    Position target;

    target.x = pacman->x;
    target.y = pacman->y;

    return target;
}

Position getPinkyTarget(Pacman *pacman) {
    Position target;

    target.x = pacman->x;
    target.y = pacman->y;

    int offset = 4 * TILE_SIZE;

    switch (pacman->currentDir) {
        case DIR_UP:
            target.y -= offset;
            break;

        case DIR_DOWN:
            target.y += offset;
            break;

        case DIR_LEFT:
            target.x -= offset;
            break;

        case DIR_RIGHT:
            target.x += offset;
            break;

        default:
            break;
    }

    return target;
}

Position getInkyTarget(Pacman *pacman, Ghost *blinky) {
    Position ahead;

    ahead.x = pacman->x;
    ahead.y = pacman->y;

    int offset = 2 * TILE_SIZE;

    switch (pacman->currentDir) {
        case DIR_UP:
            ahead.y -= offset;
            break;

        case DIR_DOWN:
            ahead.y += offset;
            break;

        case DIR_LEFT:
            ahead.x -= offset;
            break;

        case DIR_RIGHT:
            ahead.x += offset;
            break;

        default:
            break;
    }

    Position target;

    target.x = ahead.x + (ahead.x - blinky->x);
    target.y = ahead.y + (ahead.y - blinky->y);

    return target;
}

Position getGhostTarget(Ghost *ghost, Pacman *pacman, Ghost *blinky) {
    Position target;

    if (ghost->hasReachCorner == 0) {
        int minX = MAP_OFFSET_X + TILE_SIZE;
        int maxX = MAP_OFFSET_X + (MAP_WIDTH - 2) * TILE_SIZE;
        int minY = MAP_OFFSET_Y + 2 * TILE_SIZE;

        switch (ghost->type) {
            case GHOST_BLINKY:
                target.x = maxX;
                target.y = minY;
                break;

            case GHOST_PINKY:
                target.x = minX;
                target.y = minY;
                break;

            case GHOST_INKY:
                target.x = maxX;
                target.y = minY;
                break;

            default:
                target.x = maxX;
                target.y = minY;
                break;
        }

        int dx = ghost->x - target.x;
        int dy = ghost->y - target.y;
        if ((dx * dx + dy * dy) < (TILE_SIZE * TILE_SIZE)) {
            ghost->hasReachCorner = 1;
        }

        return target; 
    }

    switch (ghost->type) {
        case GHOST_BLINKY:
            return getBlinkyTarget(pacman);

        case GHOST_PINKY:
            return getPinkyTarget(pacman);

        case GHOST_INKY:
            return getInkyTarget(pacman, blinky);

        default:
            return getBlinkyTarget(pacman);
    }
}


static Direction calculateNextGhostDir(Ghost *g, int targetX, int targetY) {

    Direction directions[4] = {DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT};
    Direction bestDirection = DIR_NONE;
    long minimumDistance = 99999999;

    int step = g->speed == 1 ? 2 : g->speed;

    for (int i = 0; i < 4; i++) {
        Direction direction = directions[i];

        if (isOppositeDir(direction, g->previousDir)) {
            continue;
        }

        if (!canMove(g->x, g->y, direction, TILE_SIZE)) {
            continue;
        }

        int nextX = g->x;
        int nextY = g->y;

        switch (direction) {
            case DIR_UP: nextY -= step; break;
            case DIR_DOWN: nextY += step; break;
            case DIR_LEFT: nextX -= step; break;
            case DIR_RIGHT: nextX += step; break;
            default: break;
        }

        long dx = nextX - targetX;
        long dy = nextY - targetY;
        long distance = dx * dx + dy * dy;

        if (distance < minimumDistance) {
            minimumDistance = distance;
            bestDirection = direction;
        }
    }

    if (bestDirection != DIR_NONE) {
        return bestDirection;
    }

    Direction reverseDirection = oppositeDirection(g->previousDir);

    if (reverseDirection != DIR_NONE && canMove(g->x, g->y, reverseDirection, step)) {
        return reverseDirection;
    }

    return DIR_NONE;
}

void getOutOfBox(Ghost *g){
    int speed = g->speed;
    if (speed <= 0) speed = 1;

    if (g->x < GHOST_SPAWN_X) {
        g->currentDir = DIR_RIGHT;
        if (GHOST_SPAWN_X - g->x <= speed) g->x = GHOST_SPAWN_X;
        else g->x += speed;
        return; 
    } else if (g->x > GHOST_SPAWN_X) {
        g->currentDir = DIR_LEFT;
        if (g->x - GHOST_SPAWN_X <= speed) g->x = GHOST_SPAWN_X;
        else g->x -= speed;
        return; 
    }

    int currentStep = -g->releaseWaitTime;
    if (currentStep >= ROUTE_STEPS - 1) {
        g->releaseWaitTime = 0;
        return;
    }

    int targetTileX = escapeRoute[g->hasReachCorner + 1][0];
    int targetTileY = escapeRoute[g->hasReachCorner + 1][1];
    int targetPixelX = MAP_OFFSET_X + targetTileX * TILE_SIZE;
    int targetPixelY = MAP_OFFSET_Y + targetTileY * TILE_SIZE;

    if (g->x < targetPixelX) {
        g->currentDir = DIR_RIGHT;
        if (targetPixelX - g->x <= speed) {
            g->x = targetPixelX;
        } else {
            g->x += speed;
        }
    } else if (g->x > targetPixelX) {
        g->currentDir = DIR_LEFT;
        if (g->x - targetPixelX <= speed) {
            g->x = targetPixelX;
        } else {
            g->x -= speed;
        }
    } else if (g->y < targetPixelY) {
        g->currentDir = DIR_DOWN;
        if (targetPixelY - g->y <= speed) {
            g->y = targetPixelY;
        } else {
            g->y += speed;
        }
    } else if (g->y > targetPixelY) {
        g->currentDir = DIR_UP;
        if (g->y - targetPixelY <= speed) {
            g->y = targetPixelY;
        } else {
            g->y -= speed;
        }
    }

    if (g->x == targetPixelX && g->y == targetPixelY) {
        g->releaseWaitTime--; 
    }

    if (g->currentDir != DIR_NONE) {
        g->previousDir = g->currentDir;
    }
}


void updateGhost(Ghost *g, Pacman *p, Ghost *blinky) {
    if(g->releaseWaitTime > 0){
        g->releaseWaitTime--;
        if (g->releaseWaitTime == 0) {
            g->releaseWaitTime = -1; 
            g->hasReachCorner = 0;   
        }
        return;
    }

    if (g->x == GHOST_SPAWN_X && g->y == GHOST_SPAWN_Y && g->mode == GHOST_FRIGHTENED) {
        return;
    }

    if(g->releaseWaitTime < 0){
        getOutOfBox(g);
        return;
    }
    
    int speed = g->speed;
    if (speed <= 0) speed = 1;
    int offsetX = (g->x - MAP_OFFSET_X) % TILE_SIZE;
    int offsetY = (g->y - MAP_OFFSET_Y) % TILE_SIZE;

    if (offsetX == 0 && offsetY == 0) {
        Position target = getGhostTarget(g, p, blinky);
        Direction nextDir = calculateNextGhostDir(g, target.x, target.y);
        if (nextDir != DIR_NONE) {
            g->currentDir = nextDir;
        }
    }

    if (g->currentDir != DIR_NONE) {
        g->previousDir = g->currentDir;
    }

    switch (g->currentDir) {
        case DIR_UP:    g->y -= speed; break;
        case DIR_DOWN:  g->y += speed; break;
        case DIR_LEFT:  g->x -= speed; break;
        case DIR_RIGHT: g->x += speed; break;
        default: break;
    }
}


void updatePlayerGhost(Ghost *g, Direction inputDir) {
    int speed = g->speed;

    if (speed <= 0) {
        speed = 1;
    }

    if (inputDir != DIR_NONE) {

        if (isOppositeDirection(inputDir, g->currentDir)) {
            g->currentDir = inputDir;
            g->desiredDir = inputDir;
        } else {
            g->desiredDir = inputDir;
        }
    }

    tryTurnAtGrid(
        &g->x,
        &g->y,
        &g->currentDir,
        g->desiredDir,
        TURN_CHECK_DISTANCE
    );

    if (!canMove(g->x, g->y, g->currentDir, speed)) {
        return;
    }

    if (g->currentDir != DIR_NONE) {
        g->previousDir = g->currentDir;
    }

    moveInDirection(&g->x, &g->y, g->currentDir, speed);
}


uint32_t calcularDistancia(uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2) {
    int32_t dx = (int32_t)x1 - (int32_t)x2;
    int32_t dy = (int32_t)y1 - (int32_t)y2;
    return (uint32_t)((dx * dx) + (dy * dy));
}

static int isOppositeDir(Direction a, Direction b) {
    return (a == DIR_LEFT && b == DIR_RIGHT) || (a == DIR_RIGHT && b == DIR_LEFT) || (a == DIR_UP && b == DIR_DOWN) || (a == DIR_DOWN && b == DIR_UP);
}

Direction oppositeDirection(Direction dir) {
    switch (dir) {
        case DIR_UP: return DIR_DOWN;
        case DIR_DOWN: return DIR_UP;
        case DIR_LEFT: return DIR_RIGHT;
        case DIR_RIGHT: return DIR_LEFT;
        default: return DIR_NONE;
    }
}


void updateAllGhosts(
    Ghost ghosts[],
    int ghostCount,
    Pacman *pacman,
    Direction playerGhostInput
) {
    Ghost *blinky = &ghosts[GHOST_BLINKY];

    for (int i = 0; i < ghostCount; i++) {
        if (ghosts[i].controlType == GHOST_CONTROL_PLAYER) {
            updatePlayerGhost(&ghosts[i], playerGhostInput);
        } else {
            updateGhost(&ghosts[i], pacman, blinky);
        }
    }
}
void initGhosts(Ghost ghosts[]) {
    ghosts[0] = (Ghost) {
        .x = GHOST_SPAWN_X,
        .y = GHOST_SPAWN_Y,
        .currentDir = DIR_UP,
        .previousDir = DIR_UP,
        .desiredDir = DIR_NONE,
        .mode = GHOST_CHASE,
        .colorPalette = RED_GHOST_PALETTE,
        .speed = 2,
        .hasReachCorner = 0,
        .releaseWaitTime = -1,
        .type = GHOST_BLINKY,
        .controlType = GHOST_CONTROL_AI
    };

    ghosts[1] = (Ghost) {
        .x = GHOST_SPAWN_X + 2 * GHOST_W,
        .y = GHOST_SPAWN_Y,
        .currentDir = DIR_UP,
        .previousDir = DIR_UP,
        .desiredDir = DIR_NONE,
        .mode = GHOST_CHASE,
        .colorPalette = PINK_GHOST_PALETTE,
        .speed = 2,
        .hasReachCorner = 0,
        .releaseWaitTime = 150,
        .type = GHOST_PINKY,
        .controlType = GHOST_CONTROL_AI
    };

    ghosts[2] = (Ghost) {
        .x = GHOST_SPAWN_X - 2 * GHOST_W,
        .y = GHOST_SPAWN_Y,
        .currentDir = DIR_UP,
        .previousDir = DIR_UP,
        .desiredDir = DIR_NONE,
        .mode = GHOST_CHASE,
        .colorPalette = CYAN_GHOST_PALETTE,
        .speed = 2,
        .hasReachCorner = 0,
        .releaseWaitTime = 300,
        .type = GHOST_INKY,
        .controlType = GHOST_CONTROL_AI
    };
}
