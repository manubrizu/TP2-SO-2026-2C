#ifndef SOUND_DRIVER_H
#define SOUND_DRIVER_H

#include <stdint.h>
#include <lib.h> 

#define PIT_FREQUENCY 1193180
#define PIT_COMMAND_PORT 0x43
#define PIT_CHANNEL_2_PORT 0x42
#define SPEAKER_PORT 0x61

void play_sound(uint32_t nFreq);
void nosound();
void beep(uint32_t frequency, uint64_t duration);

#endif