#ifndef SYSCALLS_H
#define SYSCALLS_H

#include <stdint.h>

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

typedef struct {
    uint64_t total;
    uint64_t used;
    uint64_t free;
    uint64_t overhead;
    uint64_t usedBlocks;
    uint64_t freeBlocks;
    uint64_t largestFree;
} MemStatus;

uint64_t sys_read(uint64_t fd, char * buffer, uint64_t count);
uint64_t sys_write(uint64_t fd, const char * buffer, uint64_t count);
void     sys_clear_screen(void);
void     sys_backspace(void);
void     sys_set_cursor_position(uint64_t column, uint64_t row);
void     sys_set_cursor_enabled(uint64_t enabled);
uint64_t sys_get_msec(void);
void *   sys_malloc(uint64_t size);
void     sys_free(void * ptr);
void     sys_mem_status(MemStatus * out);

#endif