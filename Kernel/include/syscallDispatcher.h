#ifndef SYSCALL_DISPATCHER_H
#define SYSCALL_DISPATCHER_H

#include <stdint.h>
#include <keyboard.h>
#include <terminal.h>
#include <time.h>
#include <MemoryManager.h>
#include <process.h>
#include <scheduler.h>
#include <userMemory.h>

#include "semaphore.h"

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
#define SYS_CREATE_PROCESS      10
#define SYS_EXIT                11
#define SYS_GETPID              12
#define SYS_KILL                13
#define SYS_BLOCK               14
#define SYS_UNBLOCK             15
#define SYS_NICE                16
#define SYS_YIELD               17
#define SYS_WAITPID             18
#define SYS_WAIT_CHILDREN       19
#define SYS_PS                  20
#define SYS_REAP_CHILD          21
#define SYS_SEM_OPEN            22
#define SYS_SEM_WAIT            23
#define SYS_SEM_POST            24
#define SYS_SEM_CLOSE           25
#define SYS_PIPE                26
#define SYS_CLOSE               27
#define SYS_PIPE_OPEN           28
#define SYS_KILL_TREE           29
#define SYS_SEM_WAIT_PROTECTED  30
#define SYS_SEM_POST_PROTECTED  31

uint64_t syscallDispatcher(uint64_t arg1, uint64_t arg2, uint64_t arg3,
                           uint64_t arg4, uint64_t arg5, uint64_t sysID);

#endif