#ifndef _TIME_H_
#define _TIME_H_

#include <stdint.h>
#include <terminal.h>
#include <lib.h>

#define PIT_INPUT_HZ       1193180
#define TIMER_HZ           60
#define PIT_COMMAND_PORT   0x43
#define PIT_CHANNEL_0_PORT 0x40

void timer_init(void);
void timer_handler(void);
uint64_t ticks_elapsed(void);
uint64_t seconds_elapsed(void);
uint64_t msec_elapsed(void);
void delay_ms(uint64_t msec);

#endif