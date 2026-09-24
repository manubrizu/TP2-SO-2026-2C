#include <render.h>

static void drawBorder(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t color) {
    sys_draw_rect(x, y, width, 3, color);
    sys_draw_rect(x, y + height - 3, width, 3, color);
    sys_draw_rect(x, y, 3, height, color);
    sys_draw_rect(x + width - 3, y, 3, height, color);
}

void drawGameText(const char * text, uint32_t x, uint32_t y, uint32_t color, uint32_t scale) {
    TextArgs args = {
        .text  = text,
        .x     = x,
        .y     = y,
        .color = color,
        .scale = scale
    };

    sys_draw_text(&args);
}

void drawPacmanMenuScreen(void) {
    sys_draw_rect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, COLOR_BLACK);

    drawBorder(235, 70, 555, 610, COLOR_BLUE);
    drawBorder(242, 77, 541, 596, COLOR_BLUE);

    drawGameText("PACMAN", 416, 110, COLOR_YELLOW, 4);

    int startX = 375;
    int charY = 195;

    drawPacman(startX, charY + 5, DIR_RIGHT, 0);
    
    Ghost blinkyMenu = {.x = startX + 45, .y = charY, .colorPalette = RED_GHOST_PALETTE, .mode = GHOST_CHASE};
    drawGhost(&blinkyMenu);
    
    Ghost pinkyMenu = {.x = startX + 85, .y = charY, .colorPalette = PINK_GHOST_PALETTE, .mode = GHOST_CHASE};
    drawGhost(&pinkyMenu);

    Ghost inkyMenu = {.x = startX + 125, .y = charY, .colorPalette = CYAN_GHOST_PALETTE, .mode = GHOST_CHASE};
    drawGhost(&inkyMenu);
    

    drawGameText("SELECT MODE", 410, 275, COLOR_WHITE, 2);

    drawBorder(315, 325, 395, 72, COLOR_BLUE);
    drawGameText("1  ONE PLAYER", 385, 340, COLOR_YELLOW, 2);
    drawGameText("PACMAN VS CPU GHOST", 385, 370, COLOR_WHITE, 1);

    drawBorder(315, 425, 395, 72, COLOR_BLUE);
    drawGameText("2  TWO PLAYERS", 385, 440, COLOR_YELLOW, 2);
    drawGameText("PACMAN VS HUMAN GHOST", 385, 470, COLOR_WHITE, 1);

    drawGameText("PRESS q TO RETURN", 365, 560, COLOR_WHITE, 2);
}

void drawGameHud(uint32_t score, uint32_t highScore) {
    char scoreText[16];
    char highScoreText[16];
    
    sys_draw_rect(
        MAP_OFFSET_X,
        0,
        MAP_WIDTH * TILE_SIZE,
        MAP_OFFSET_Y,
        COLOR_BLACK
    );

    drawGameText("1UP",        MAP_OFFSET_X + 58,  8, COLOR_WHITE, 2);
    drawGameText("HIGH SCORE", MAP_OFFSET_X + 252, 8, COLOR_WHITE, 2);

    if (score == 0) {
        drawGameText("00", MAP_OFFSET_X + 66, 34, COLOR_WHITE, 2);
    } 
    else {
        intToStr(score, scoreText);
        drawGameText(scoreText, MAP_OFFSET_X + 66, 34, COLOR_WHITE, 2);
    }

    intToStr(highScore, highScoreText);
    drawGameText(highScoreText, MAP_OFFSET_X + 292, 34, COLOR_WHITE, 2);
}

void drawPacman(uint32_t x, uint32_t y, Direction dir, int frame) {
    SpriteArgs args = {
        .x       = x,
        .y       = y,
        .sprite  = (const uint8_t *)pacmanAnimations[dir-1][frame],
        .w       = PACMAN_WIDTH,
        .h       = PACMAN_HEIGHT,
        .palette = PACMAN_PALETTE
    };
    sys_draw_sprite(&args);
}

void drawGhost(Ghost * g) {
    SpriteArgs args = {
        .x       = g->x,
        .y       = g->y,
        .sprite  = (const uint8_t *)ghostSprite,
        .w       = GHOST_W,
        .h       = GHOST_H,
        .palette = g->colorPalette
    };
    if(g->mode == GHOST_FRIGHTENED){
        args.palette = FRIGHTENED_GHOST_PALLETE;
        args.sprite = (const uint8_t *)frightenedGhostSprite;
    }
    sys_draw_sprite(&args);
}

void drawAllGhosts(Ghost ghosts[], int ghostCount) {
    for (int i = 0; i < ghostCount; i++) {
        drawGhost(&ghosts[i]);
    }
}

void drawFruit(int x, int y) {
    SpriteArgs args = {
        .x  = x,
        .y  = y,
        .sprite = (const uint8_t *)cherryFruit,
        .w  = FRUIT_TILE_SIZE,
        .h  = FRUIT_TILE_SIZE,
        .palette = FRUIT_PALETTE
    };
    sys_draw_sprite(&args);
}

void drawGameOverScreen(void) {
    sys_draw_rect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, COLOR_BLACK);
    drawGameText("GAME OVER", 380, 355, COLOR_RED, 3);
    drawGameText("PRESS q TO RETURN", 350, 420, COLOR_WHITE, 2);
}

void drawVictoryScreen(void) {
    sys_draw_rect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, COLOR_BLACK);
    drawGameText("YOU WON!", 390, 355, COLOR_GREEN, 3);
    drawGameText("PRESS q TO RETURN", 330, 420, COLOR_WHITE, 2);
}

void drawRemainingDot(uint32_t tileX, uint32_t tileY, uint8_t remainingDots[MAP_HEIGHT][MAP_WIDTH]) {
    if (tileX >= MAP_WIDTH || tileY >= MAP_HEIGHT) {
        return;
    }

    if (remainingDots[tileY][tileX] == 1) {
        uint32_t dotX = MAP_OFFSET_X + tileX * TILE_SIZE + TILE_SIZE / 2 - 2;
        uint32_t dotY = MAP_OFFSET_Y + tileY * TILE_SIZE + TILE_SIZE / 2 - 2;
        sys_draw_rect(dotX, dotY, 4, 4, COLOR_YELLOW);
    } else if (remainingDots[tileY][tileX] == 2) {
        uint32_t dotX = MAP_OFFSET_X + tileX * TILE_SIZE + TILE_SIZE / 2 - 5;
        uint32_t dotY = MAP_OFFSET_Y + tileY * TILE_SIZE + TILE_SIZE / 2 - 5;
        sys_draw_rect(dotX, dotY, 10, 10, COLOR_YELLOW);
    }
}

void drawRemainingDots(uint8_t remainingDots[MAP_HEIGHT][MAP_WIDTH]) {
    for (uint32_t tileY = 0; tileY < MAP_HEIGHT; tileY++) {
        for (uint32_t tileX = 0; tileX < MAP_WIDTH; tileX++) {
            drawRemainingDot(tileX, tileY, remainingDots);
        }
    }
}

void restoreEntityBackground(int oldX, int oldY, int width, int height, uint8_t remainingDots[MAP_HEIGHT][MAP_WIDTH]) {
    int leftTile = (oldX - MAP_OFFSET_X) / TILE_SIZE;
    int rightTile = (oldX + width - 1 - MAP_OFFSET_X) / TILE_SIZE;
    int topTile = (oldY - MAP_OFFSET_Y) / TILE_SIZE;
    int bottomTile = (oldY + height - 1 - MAP_OFFSET_Y) / TILE_SIZE;

    for (int tileY = topTile; tileY <= bottomTile; tileY++) {
        for (int tileX = leftTile; tileX <= rightTile; tileX++) {
            if (tileX < 0 || tileX >= MAP_WIDTH || tileY < 0 || tileY >= MAP_HEIGHT) {
                continue;
            }

            drawMapTile((uint32_t)tileX, (uint32_t)tileY);
            drawRemainingDot((uint32_t)tileX, (uint32_t)tileY, remainingDots);
        }
    }
}