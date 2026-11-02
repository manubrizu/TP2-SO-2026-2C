// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <time.h>
#include <stdint.h>

static volatile uint64_t ticks = 0;

void timer_init(void) {
    uint16_t divisor = (uint16_t)(PIT_INPUT_HZ / TIMER_HZ);
    outb(PIT_COMMAND_PORT, 0x36);
    outb(PIT_CHANNEL_0_PORT, divisor & 0xFF);
    outb(PIT_CHANNEL_0_PORT, (divisor >> 8) & 0xFF);
}

void timer_handler(void) {
    ticks++;
    if (ticks % (TIMER_HZ / 2) == 0) {
        terminalToggleCursor();
    }
}

uint64_t ticks_elapsed(void) {
    return ticks;
}

uint64_t seconds_elapsed(void) {
    return ticks / TIMER_HZ;
}

uint64_t msec_elapsed(void) {
    return (ticks * 1000) / TIMER_HZ;
}