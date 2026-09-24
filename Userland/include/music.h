#ifndef MUSIC_H
#define MUSIC_H

#include <stdint.h>
#include <syscalls.h>

#define MELODY_LENGTH (sizeof(backgroundMelody) / sizeof(backgroundMelody[0]))
#define LEN_FRIGHTENED (sizeof(melodyFrightened) / sizeof(melodyFrightened[0]))

void init_game_music(void);
void update_game_music(void);
void stop_game_music(void);
void fruit_music(void);
void set_ghost_frightened_music(int isFrightened);
void play_game_over_music(void);
void play_victory_music(void);

#endif