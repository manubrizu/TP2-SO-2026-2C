#include <game_input.h>

GameInput readGameInput(void) {
    GameInput input;

    input.pacmanDir = DIR_NONE;
    input.ghostDir = DIR_NONE;
    input.quit = 0;

    char c;

    while (sys_read(0, &c, 1) > 0) {
        if (c == 'q' || c == 'Q') {
            input.quit = 1;
        }

        // Player 1: Pac-Man
        if (c == 'w' || c == 'W') {
            input.pacmanDir = DIR_UP;
        } else if (c == 's' || c == 'S') {
            input.pacmanDir = DIR_DOWN;
        } else if (c == 'a' || c == 'A') {
            input.pacmanDir = DIR_LEFT;
        } else if (c == 'd' || c == 'D') {
            input.pacmanDir = DIR_RIGHT;
        }

        // Player 2: fantasma
        if (c == 'i' || c == 'I') {
            input.ghostDir = DIR_UP;
        } else if (c == 'k' || c == 'K') {
            input.ghostDir = DIR_DOWN;
        } else if (c == 'j' || c == 'J') {
            input.ghostDir = DIR_LEFT;
        } else if (c == 'l' || c == 'L') {
            input.ghostDir = DIR_RIGHT;
        }
    }

    return input;
}