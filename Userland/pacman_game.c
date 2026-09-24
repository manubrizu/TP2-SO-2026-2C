#include <pacman_game.h>

static void clearKeyboardBuffer(void);

static void clearKeyboardBuffer(void) {
    char c;
    while (tryGetChar(&c)) {}
}

static uint32_t rtcToSeconds(RTC time) {
    return time.hours * 3600 + time.minutes * 60 + time.seconds;
}

static uint32_t elapsedSeconds(uint32_t startSeconds, uint32_t currentSeconds) {
    if (currentSeconds >= startSeconds) {
        return currentSeconds - startSeconds;
    }

    return 86400 - startSeconds + currentSeconds;
}

static void waitForQuitAndReturn(void) {
    char key = 0;

    while (key != 'q') {
        key = getChar();
    }

    clearKeyboardBuffer();
    clearScreen();
}

static void finishWithGameOver(void) {
    stop_game_music();
    drawGameOverScreen();
    play_game_over_music();
    waitForQuitAndReturn();
}

static void finishWithVictory(void) {
    stop_game_music();
    drawVictoryScreen();
    play_victory_music();
    waitForQuitAndReturn();
}

void pacmanMenu(void) {
    char option;

    while (1) {
        clearKeyboardBuffer();
        clearScreen();
        drawPacmanMenuScreen();
        option = getChar();

        switch (option) {
            case '1':
                startPacmanGame(GAME_MODE_SINGLE_PLAYER);
                break;

            case '2':
                startPacmanGame(GAME_MODE_TWO_PLAYERS);
                break;

            case 'q':
                clearKeyboardBuffer();
                clearScreen();
                return;

            default:
                break;
        }
    }
}

void startPacmanGame(GameMode mode) {
    uint32_t score = 0;
    uint32_t previousScore = 0;
    uint32_t highScore = INITIAL_HIGH_SCORE;
    int frame = 0;
    int count = 0;
    uint8_t remainingDots[MAP_HEIGHT][MAP_WIDTH] = {
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,1,1,1,1,1,1,1,1,1,1,1,1,0,0,1,1,1,1,1,1,1,1,1,1,1,1,0},
    {0,2,0,0,0,0,1,0,0,0,0,0,1,0,0,1,0,0,0,0,0,1,0,0,0,0,2,0},
    {0,1,0,0,0,0,1,0,0,0,0,0,1,0,0,1,0,0,0,0,0,1,0,0,0,0,1,0},
    {0,1,0,0,0,0,1,0,0,0,0,0,1,0,0,1,0,0,0,0,0,1,0,0,0,0,1,0},
    {0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0},
    {0,1,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,1,0},
    {0,1,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,1,0},
    {0,1,1,1,1,1,1,0,0,1,1,1,1,0,0,1,1,1,1,0,0,1,1,1,1,1,1,0},
    {0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0},
    {0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0},
    {0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0},
    {0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0},
    {0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0},
    {0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0},
    {0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0},
    {0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0},
    {0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0},
    {0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0},
    {0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0},
    {0,1,1,1,1,1,1,1,1,1,1,1,1,0,0,1,1,1,1,1,1,1,1,1,1,1,1,0},
    {0,1,0,0,0,0,1,0,0,0,0,0,1,0,0,1,0,0,0,0,0,1,0,0,0,0,1,0},
    {0,1,0,0,0,0,1,0,0,0,0,0,1,0,0,1,0,0,0,0,0,1,0,0,0,0,1,0},
    {0,2,1,1,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,1,1,2,0},
    {0,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,0,0,0},
    {0,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,0,0,0},
    {0,1,1,1,1,1,1,0,0,1,1,1,1,0,0,1,1,1,1,0,0,1,1,1,1,1,1,0},
    {0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0},
    {0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0},
    {0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
};

    RTC currentTime;
    RTC frightenedStartTime;
    int frightenedTimerActive = 0;
    clearScreen();

    drawGameHud(score, highScore);
    drawMap();
    drawRemainingDots(remainingDots);
    

    Ghost ghosts[GHOST_COUNT];
    initGhosts(ghosts);

    if (mode == GAME_MODE_TWO_PLAYERS) {
        ghosts[0].controlType = GHOST_CONTROL_PLAYER;
    }

    drawAllGhosts(ghosts, GHOST_COUNT);
    
    Fruit fruit;
    initFruit(&fruit);

    Pacman pacman;
    initPacman(&pacman);

    init_game_music();
    clearKeyboardBuffer();
    drawPacman(pacman.x, pacman.y, pacman.currentDir, frame);

    uint64_t previousRefreshMs = sys_get_msec();

    while (1) {
        while ((sys_get_msec() - previousRefreshMs) < FRAME_MS);

        previousRefreshMs = sys_get_msec();
        update_game_music();

        int oldX = pacman.x;
        int oldY = pacman.y;

        GameInput input = readGameInput();

        if (input.quit) {
            clearKeyboardBuffer();
            stop_game_music();
            clearScreen();
            return;
        }

        if (input.pacmanDir != DIR_NONE) {
            pacman.desiredDir = input.pacmanDir;
        }

        updatePacman(&pacman);

        int bigDot = eatDotIfPresent(&pacman, remainingDots, &score);

        if (bigDot) {
            setAllGhostsFrightened(ghosts, GHOST_COUNT);
            frightenedTimerActive = 1;
            set_ghost_frightened_music(1);
            sys_get_time(&frightenedStartTime);
        }

        sys_get_time(&currentTime);
        if (frightenedTimerActive) {
            uint32_t elapsedFrightenedSeconds = elapsedSeconds(rtcToSeconds(frightenedStartTime), rtcToSeconds(currentTime));

            int frightenedCount = 0;
            for (int i = 0; i < GHOST_COUNT; i++) {
                if (ghosts[i].mode == GHOST_FRIGHTENED) {
                    frightenedCount++;
                }
            }

            if (elapsedFrightenedSeconds >= FRIGHTENED_DURATION || frightenedCount == 0) {
                setAllGhostsChase(ghosts, GHOST_COUNT);
                frightenedTimerActive = 0;
                set_ghost_frightened_music(0);
            }
        }
        int oldGhostX[GHOST_COUNT];
        int oldGhostY[GHOST_COUNT];

        for (int i = 0; i < GHOST_COUNT; i++) {
            oldGhostX[i] = ghosts[i].x;
            oldGhostY[i] = ghosts[i].y;
        }

        Ghost *blinky = &ghosts[0];

        for (int i = 0; i < GHOST_COUNT; i++) {
            if (ghosts[i].controlType == GHOST_CONTROL_PLAYER) {
                updatePlayerGhost(&ghosts[i], input.ghostDir);
            } else {
                updateGhost(&ghosts[i], &pacman, blinky);
            }
        }

        if (oldX != pacman.x || oldY != pacman.y) {
            restoreEntityBackground(oldX, oldY, PACMAN_WIDTH, PACMAN_HEIGHT, remainingDots);
        }

        for (int i = 0; i < GHOST_COUNT; i++) {
            if (oldGhostX[i] != ghosts[i].x || oldGhostY[i] != ghosts[i].y) {
                restoreEntityBackground(oldGhostX[i], oldGhostY[i], GHOST_W, GHOST_H, remainingDots);
            }
        }

        if (fruit.active == 1) {
            drawFruit(fruit.x, fruit.y);
        }

        drawAllGhosts(ghosts, GHOST_COUNT);
        

        for (int i = 0; i < GHOST_COUNT; i++) {
            Ghost *g = &ghosts[i];

            if (!hitboxOverlap(pacman.x, pacman.y, PACMAN_WIDTH, PACMAN_HEIGHT, g->x, g->y, GHOST_W, GHOST_H)) {
                continue;
            }

            if (g->mode == GHOST_CHASE) {
                finishWithGameOver();
                return;
            }

            if (g->mode == GHOST_FRIGHTENED) {
                score += GHOST_SCORE;
                restoreEntityBackground(g->x, g->y, GHOST_W, GHOST_H, remainingDots);
                resetGhost(g);
                if (fruit.active == 1) {
                    drawFruit(fruit.x, fruit.y);
                }
            }
        }

        if (score >= FRUIT_APPEAR_SCORE && fruit.active == 0) {
            fruit.active = 1; 
            drawFruit(fruit.x, fruit.y); 
        }

        if (fruit.active == 1) {
            int sigueActiva = check_collisions(&pacman, &fruit); 
            if (sigueActiva == 0) {
                score += FRUIT_SCORE; 
                fruit.active = 2; 
                fruit_music();
            }
        }
        
        
        if(previousScore != score){
            drawGameHud(score , highScore);
            previousScore = score;
        }

        count++;

        if (count > 2) {
            count = 0;
            frame++;

            if (frame > 2) {
                frame = 0;
            }
        }

        if (pacman.moving) {
            drawPacman(pacman.x, pacman.y, pacman.currentDir, frame);
        } else {
            drawPacman(pacman.x, pacman.y, pacman.currentDir, 2);
        }

        if (checkVictory(remainingDots)) {
            finishWithVictory();
            return;
        }
}
}



