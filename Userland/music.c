#include <music.h>

static const uint32_t backgroundMelody[] = {
   247, 494, 370, 311, 494, 370, 311, 0,
    262, 523, 392, 330, 523, 392, 330, 0,
    247, 494, 370, 311, 494, 370, 311, 0,
    311, 330, 349, 370, 392, 415, 440, 494, 988
};

static const uint8_t backgroundDurations[] = {
  4, 4, 4, 4, 2, 2, 6, 2,
    4, 4, 4, 4, 2, 2, 6, 2,
    4, 4, 4, 4, 2, 2, 6, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 8
};

static const uint32_t gameOverMelody[] = { 880, 831, 784, 740, 698, 659, 622, 587, 554, 523, 494, 440, 392, 349, 293, 220 };
static const uint32_t victoryMelody[] = { 440, 554, 659, 880, 554, 659, 880, 1109, 1318, 1760 };
static const uint32_t melodyFrightened[] = { 440, 494, 554, 587, 554, 494 };
static const uint8_t durationsFrightened[] = { 1,   1,   1,   1,   1,   1 };

static uint32_t music_current_note_index = 0;
static uint32_t music_frame_counter = 0;
static uint32_t sfx_cooldown_frames = 0;
static int is_frightened_mode = 0;

void init_game_music(void) {
    music_current_note_index = 0;
    music_frame_counter = 0;
    sfx_cooldown_frames = 0;
    is_frightened_mode = 0;
    sys_play_music(backgroundMelody[0]);
}

void update_game_music(void) {
    if (sfx_cooldown_frames > 0) {
        sfx_cooldown_frames--;
        return; 
    }

    music_frame_counter++;
  
    const uint32_t* currentMelody = is_frightened_mode ? melodyFrightened : backgroundMelody;
    const uint8_t* currentDurations = is_frightened_mode ? durationsFrightened : backgroundDurations;
    uint32_t currentLength = is_frightened_mode ? LEN_FRIGHTENED : MELODY_LENGTH;

    if (music_frame_counter >= currentDurations[music_current_note_index]) {
        music_frame_counter = 0;
        music_current_note_index = (music_current_note_index + 1) % currentLength;
        
        uint32_t nextFreq = currentMelody[music_current_note_index];
        if (nextFreq == 0) {
            sys_stop_sound(); 
        } else {
            sys_play_music(nextFreq);
        }
    }
    
}

void stop_game_music(void) {
    sys_stop_sound();
}

void fruit_music(void) {
    sys_stop_sound();
    
    
    sys_play_sound(523, 15000000); 
    sys_play_sound(659, 15000000); 
    sys_play_sound(784, 15000000); 
    sys_play_sound(1047, 30000000); 
    
    sys_stop_sound();
    
    sfx_cooldown_frames = 25; 
    music_current_note_index = 0;
    music_frame_counter = 0;
}

void set_ghost_frightened_music(int isFrightened){
    if (is_frightened_mode != isFrightened) {
        is_frightened_mode = isFrightened;
        music_current_note_index = 0;
        music_frame_counter = 0;
        sys_stop_sound();
    }
}

void play_game_over_music(void) {
    sys_stop_sound();
    
    for (int i = 0; i < 16; i++) {
        sys_play_sound(gameOverMelody[i], 8000000);
    }
    
    sys_stop_sound();
}

void play_victory_music(void) {
    sys_stop_sound();
    
    for (int i = 0; i < 10; i++) {
        sys_play_sound(victoryMelody[i], 12000000); 
    }
    
    sys_stop_sound();
}