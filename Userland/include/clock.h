#ifndef CLOCK_H
#define CLOCK_H

#include <stdint.h>
#include <stdio.h>
#include <syscalls.h>

#define TIME_ROW       2
#define HOUR_TENS_COL  7
#define HOUR_UNITS_COL 8
#define MIN_TENS_COL   10
#define MIN_UNITS_COL  11
#define SEC_TENS_COL   13
#define SEC_UNITS_COL  14

typedef struct {
    uint8_t seconds;
    uint8_t minutes;
    uint8_t hours;
    uint8_t day;
    uint8_t month;
    uint8_t year;
} RTC;

void displayClock();

#endif