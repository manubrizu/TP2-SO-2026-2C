#ifndef RENDER_H
#define RENDER_H

#include <types.h>
#include <ghosts.h>
#include <stdint.h>
#include <map.h>
#include <sprites.h>
#include <colors.h>
#include <libString.h>
#include <syscalls.h>

#define SCREEN_WIDTH  1024
#define SCREEN_HEIGHT 768


void drawPacman(uint32_t x, uint32_t y, Direction dir, int frame);
void drawGhost(Ghost * g);
void drawAllGhosts(Ghost ghosts[], int ghostCount);
void drawGameText(const char * text, uint32_t x, uint32_t y, uint32_t color, uint32_t scale);
void drawFruit(int x, int y);
void drawPacmanMenuScreen(void);
void drawGameHud(uint32_t score, uint32_t highScore);
void drawGameOverScreen(void);
void drawVictoryScreen(void);
void drawRemainingDot(uint32_t tileX, uint32_t tileY, uint8_t remainingDots[MAP_HEIGHT][MAP_WIDTH]);
void drawRemainingDots(uint8_t remainingDots[MAP_HEIGHT][MAP_WIDTH]);
void restoreEntityBackground(int oldX, int oldY, int width, int height, uint8_t remainingDots[MAP_HEIGHT][MAP_WIDTH]);

#endif