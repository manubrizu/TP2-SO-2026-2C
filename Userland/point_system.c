#include <point_system.h>

int eatDotIfPresent(Pacman *pacman, uint8_t remainingDots[MAP_HEIGHT][MAP_WIDTH], uint32_t *pointScore) {
    uint32_t leftTile   = (pacman->x - MAP_OFFSET_X) / TILE_SIZE;
    uint32_t rightTile  = (pacman->x + PACMAN_WIDTH - 1 - MAP_OFFSET_X) / TILE_SIZE;
    uint32_t topTile    = (pacman->y - MAP_OFFSET_Y) / TILE_SIZE;
    uint32_t bottomTile = (pacman->y + PACMAN_HEIGHT - 1 - MAP_OFFSET_Y) / TILE_SIZE;
    int eatenBigDot = 0;

    for (uint32_t tileY = topTile; tileY <= bottomTile && tileY < MAP_HEIGHT; tileY++) {
        for (uint32_t tileX = leftTile; tileX <= rightTile && tileX < MAP_WIDTH; tileX++) {

            if (remainingDots[tileY][tileX] == 0) {
                continue;
            }

            uint32_t dotPixelX = MAP_OFFSET_X + tileX * TILE_SIZE;
            uint32_t dotPixelY = MAP_OFFSET_Y + tileY * TILE_SIZE;

            if (hitboxOverlap(
                pacman->x, pacman->y, PACMAN_WIDTH, PACMAN_HEIGHT,
                dotPixelX, dotPixelY, TILE_SIZE, TILE_SIZE
            )) {
                if (remainingDots[tileY][tileX] == 2) {
                    *pointScore += BIG_DOT_SCORE;
                    eatenBigDot = 1;

                    sys_draw_rect(
                        dotPixelX,
                        dotPixelY,
                        TILE_SIZE,
                        TILE_SIZE,
                        COLOR_BLACK
                    );
                } else {
                    *pointScore += SMALL_DOT_SCORE;
                }

                remainingDots[tileY][tileX] = 0;
            }
        }
    }
    return eatenBigDot;
}


int checkVictory(uint8_t remainingDots[MAP_HEIGHT][MAP_WIDTH]) {
    for (uint32_t tileY = 0; tileY < MAP_HEIGHT; tileY++) {
        for (uint32_t tileX = 0; tileX < MAP_WIDTH; tileX++) {
            if (remainingDots[tileY][tileX] == 1 || remainingDots[tileY][tileX] == 2) {
                return 0; 
            }
        }
    }
    return 1; 
}

int check_collisions(Pacman *pacman, Fruit * fruit) {

    if (hitboxOverlap(pacman->x, pacman->y, PACMAN_HEIGHT, PACMAN_WIDTH,
                      fruit->x, fruit->y, FRUIT_TILE_SIZE, FRUIT_TILE_SIZE)) {
        sys_draw_rect(fruit->x, fruit->y, FRUIT_TILE_SIZE, FRUIT_TILE_SIZE, COLOR_BLACK);
        return 0;
    }
    return 1;
}

void initFruit(Fruit *fruit) {
    fruit->x = FRUIT_SPAWN_X;
    fruit->y = FRUIT_SPAWN_Y;
    fruit->active = 0;
}
