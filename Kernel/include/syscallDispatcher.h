#ifndef SYSCALL_DISPATCHER_H
#define SYSCALL_DISPATCHER_H

#include <stdint.h>
#include <keyboard.h>
#include <terminal.h>
#include <timeRTC.h>
#include <registers.h>
#include <graphics.h>
#include <videoDriver.h>
#include <cracker.h>
#include <time.h>
#include <soundDriver.h>

#define SYS_READ                 0
#define SYS_WRITE                1
#define SYS_CLEAR_SCREEN         2
#define SYS_DRAW_RECT            3
#define SYS_SET_FONT_SIZE        4
#define SYS_GET_TIME             5
#define SYS_GET_REGS             6
#define SYS_BACKSPACE            7
#define SYS_DRAW_SPRITE          8
#define SYS_SET_CURSOR_POSITION  9
#define SYS_SET_CURSOR_ENABLED   10
#define SYS_DRAW_TEXT            11
#define SYS_PLAY_SOUND           12
#define SYS_STOP_SOUND           13
#define SYS_DELAY_MS             14
#define SYS_GET_MSEC             15
#define SYS_PLAY_MUSIC           16
#define SYS_SET_TARGET_HASH      17
#define SYS_GET_TARGET_HASH      18

uint64_t syscallDispatcher(uint64_t fd, uint64_t buffer, uint64_t count, uint64_t arg4, uint64_t arg5, uint64_t sysID);

#endif