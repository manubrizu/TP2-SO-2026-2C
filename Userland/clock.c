#include <clock.h>

static void printDigitAt(uint8_t digit, uint64_t column, uint64_t row) {
    setCursorPosition(column, row);
    putChar('0' + digit);
}

static void drawClockScreen(void) {
    clearScreen();

    printf("Digital Clock\n");
    printf("----------------\n");
    printf(" Time: 00:00:00\n");
    printf("----------------\n");
    printf(" Press q to exit.\n");
}

static void updateTwoDigits(uint8_t current, uint8_t previous, uint64_t tensColumn, uint64_t unitsColumn) {
    uint8_t currentTens = current / 10;
    uint8_t currentUnits = current % 10;

    uint8_t previousTens = previous / 10;
    uint8_t previousUnits = previous % 10;

    if (currentTens != previousTens) {
        printDigitAt(currentTens, tensColumn, TIME_ROW);
    }

    if (currentUnits != previousUnits) {
        printDigitAt(currentUnits, unitsColumn, TIME_ROW);
    }
}

void displayClock(void) {
    RTC currentTime;
    RTC previousTime;

    previousTime.hours = 255;
    previousTime.minutes = 255;
    previousTime.seconds = 255;

    setCursorEnabled(0);
    drawClockScreen();

    while (1) {
        sys_get_time(&currentTime);

        updateTwoDigits(currentTime.hours, previousTime.hours, HOUR_TENS_COL, HOUR_UNITS_COL);
        updateTwoDigits(currentTime.minutes, previousTime.minutes, MIN_TENS_COL, MIN_UNITS_COL);
        updateTwoDigits( currentTime.seconds, previousTime.seconds, SEC_TENS_COL, SEC_UNITS_COL);

        previousTime = currentTime;

        char c;
        if (tryGetChar(&c)) {
            if (c == 'q') {
                clearScreen();
                setCursorEnabled(1);
                return;
            }
        }
    }
}