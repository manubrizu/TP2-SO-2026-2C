#include <movement.h>

int canMove(int x, int y, Direction dir, int distance) {
    int nextX = x;
    int nextY = y;

    switch (dir) {
        case DIR_UP:    nextY -= distance; break;
        case DIR_DOWN:  nextY += distance; break;
        case DIR_LEFT:  nextX -= distance; break;
        case DIR_RIGHT: nextX += distance; break;
        default: return 0;
    }

    int left   = nextX + PACMAN_HITBOX_MARGIN;
    int right  = nextX + PACMAN_WIDTH - 1 - PACMAN_HITBOX_MARGIN;
    int top    = nextY + PACMAN_HITBOX_MARGIN;
    int bottom = nextY + PACMAN_HEIGHT - 1 - PACMAN_HITBOX_MARGIN;

    switch (dir) {
        case DIR_UP:    return !mapIsWallAtPixel(left, top)    && !mapIsWallAtPixel(right, top);
        case DIR_DOWN:  return !mapIsWallAtPixel(left, bottom) && !mapIsWallAtPixel(right, bottom);
        case DIR_LEFT:  return !mapIsWallAtPixel(left, top)    && !mapIsWallAtPixel(left, bottom);
        case DIR_RIGHT: return !mapIsWallAtPixel(right, top)   && !mapIsWallAtPixel(right, bottom);
        default:        return 0;
    }
}

int snapToGridWithOffset(int value, int offset) {
    int relative = value - offset;
    int tile = relative / TILE_SIZE;
    int remainder = relative % TILE_SIZE;

    if (remainder < 0) {
        remainder += TILE_SIZE;
    }

    if (remainder >= TILE_SIZE / 2) {
        tile++;
    }

    return offset + tile * TILE_SIZE;
}

int tryTurnAtGrid(
    int *x,
    int *y,
    Direction *currentDir,
    Direction desiredDir,
    int checkDistance
) {
    if (desiredDir == *currentDir || desiredDir == DIR_NONE) {
        return 0;
    }

    int offsetX = (*x - MAP_OFFSET_X) % TILE_SIZE;
    int offsetY = (*y - MAP_OFFSET_Y) % TILE_SIZE;

    if (offsetX < 0) {
        offsetX += TILE_SIZE;
    }

    if (offsetY < 0) {
        offsetY += TILE_SIZE;
    }

    int tolerance = 3;

    int nearX = (offsetX <= tolerance) || (offsetX >= TILE_SIZE - tolerance);
    int nearY = (offsetY <= tolerance) || (offsetY >= TILE_SIZE - tolerance);

    if (nearX && nearY) {
        int snappedX = snapToGridWithOffset(*x, MAP_OFFSET_X);
        int snappedY = snapToGridWithOffset(*y, MAP_OFFSET_Y);

        if (canMove(snappedX, snappedY, desiredDir, checkDistance)) {
            *x = snappedX;
            *y = snappedY;
            *currentDir = desiredDir;
            return 1;
        }
    }

    return 0;
}

void moveInDirection(int *x, int *y, Direction dir, int speed) {
    switch (dir) {
        case DIR_UP:
            *y -= speed;
            break;

        case DIR_DOWN:
            *y += speed;
            break;

        case DIR_LEFT:
            *x -= speed;
            break;

        case DIR_RIGHT:
            *x += speed;
            break;

        default:
            break;
    }
}

int isOppositeDirection(Direction a, Direction b) {
    return (a == DIR_LEFT  && b == DIR_RIGHT) ||
           (a == DIR_RIGHT && b == DIR_LEFT)  ||
           (a == DIR_UP    && b == DIR_DOWN)  ||
           (a == DIR_DOWN  && b == DIR_UP);
}


int hitboxOverlap(uint32_t x1, uint32_t y1, uint32_t w1, uint32_t h1, uint32_t x2, uint32_t y2, uint32_t w2, uint32_t h2) {
    return x1 < x2 + w2 &&
           x1 + w1 > x2 &&
           y1 < y2 + h2 &&
           y1 + h1 > y2;
}
