#include <timeRTC.h>

static uint8_t readCMOS(uint8_t reg) {
    outb(CMOS_ADDRESS, reg);
    return inb(CMOS_DATA);
}

static int rtcIsUpdating() {
    outb(CMOS_ADDRESS, RTC_STATUS_A);
    return inb(CMOS_DATA) & 0x80;
}

static uint8_t bcdToBinary(uint8_t value) {
    return (value & 0x0F) + ((value / 16) * 10);
}

void getTime(RTC * time) {
    uint8_t statusB;

    while (rtcIsUpdating());

    time->seconds = readCMOS(RTC_SECONDS);
    time->minutes = readCMOS(RTC_MINUTES);
    time->hours   = readCMOS(RTC_HOURS);
    time->day     = readCMOS(RTC_DAY);
    time->month   = readCMOS(RTC_MONTH);
    time->year    = readCMOS(RTC_YEAR);

    statusB = readCMOS(RTC_STATUS_B);

    if (!(statusB & 0x04)) {
        time->seconds = bcdToBinary(time->seconds);
        time->minutes = bcdToBinary(time->minutes);
        time->hours   = bcdToBinary(time->hours & 0x7F) | (time->hours & 0x80);
        time->day     = bcdToBinary(time->day);
        time->month   = bcdToBinary(time->month);
        time->year    = bcdToBinary(time->year);
    }

    if (!(statusB & 0x02) && (time->hours & 0x80)) {
        time->hours = ((time->hours & 0x7F) + 12) % 24;
    }
}