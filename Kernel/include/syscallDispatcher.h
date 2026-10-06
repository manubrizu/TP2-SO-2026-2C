#ifndef SYSCALL_DISPATCHER_H
#define SYSCALL_DISPATCHER_H

#include <stdint.h>
#include <keyboard.h>
#include <terminal.h>
#include <time.h>
#include <MemoryManager.h>

#define SYS_READ                0
#define SYS_WRITE               1
#define SYS_CLEAR_SCREEN        2
#define SYS_BACKSPACE           3
#define SYS_SET_CURSOR_POSITION 4
#define SYS_SET_CURSOR_ENABLED  5
#define SYS_GET_MSEC            6
#define SYS_MALLOC              7
#define SYS_FREE                8
#define SYS_MEM_STATUS          9

uint64_t syscallDispatcher(uint64_t arg1, uint64_t arg2, uint64_t arg3,
                           uint64_t arg4, uint64_t arg5, uint64_t sysID);

#endif