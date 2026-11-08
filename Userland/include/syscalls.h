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

#define MAX_NAME_LENGTH 32

#define PIPE_READ   0
#define PIPE_WRITE  1
typedef struct {
    uint64_t total;
    uint64_t used;
    uint64_t free;
    uint64_t overhead;
    uint64_t usedBlocks;
    uint64_t freeBlocks;
    uint64_t largestFree;
} MemStatus;

typedef struct {
    int64_t  pid;
    int64_t  parentPid;
    char     name[MAX_NAME_LENGTH];
    int32_t  state;          // 0 RUNNING, 1 READY, 2 BLOCKED, 3 ZOMBIE
    uint8_t  priority;
    uint8_t  foreground;
    uint64_t stackPointer;
    uint64_t basePointer;
} ProcessInfo;

#define INHERIT_FD (-1)
typedef struct {
    uint64_t foreground;
    int64_t stdinFd;
    int64_t stdoutFd;
} ProcessIO;

typedef uint64_t (*ProcessEntry)(uint64_t argc, char *argv[]);

int64_t  sys_read(uint64_t fd, char * buffer, uint64_t count);
int64_t  sys_write(uint64_t fd, const char * buffer, uint64_t count);
void     sys_clear_screen(void);
void     sys_backspace(void);
void     sys_set_cursor_position(uint64_t column, uint64_t row);
void     sys_set_cursor_enabled(uint64_t enabled);
uint64_t sys_get_msec(void);
void *   sys_malloc(uint64_t size);
void     sys_free(void * ptr);
void     sys_mem_status(MemStatus * out);
int64_t  sys_create_process(ProcessEntry entry, uint64_t argc, char *argv[], const char *name, const ProcessIO *io);
void     sys_exit(int64_t returnValue);
int64_t  sys_getpid(void);
int64_t  sys_kill(int64_t pid);
int64_t  sys_kill_tree(int64_t pid);
int64_t  sys_block(int64_t pid);
int64_t  sys_unblock(int64_t pid);
int64_t  sys_nice(int64_t pid, uint64_t priority);
void     sys_yield(void);
int64_t  sys_waitpid(int64_t pid);
void     sys_wait_children(void);
uint64_t sys_ps(ProcessInfo *buffer, uint64_t maxCount);
int64_t  sys_reap_child(void);
int64_t  sys_sem_open(const char *name, uint64_t initialValue);
int64_t  sys_sem_wait(const char *name);
int64_t  sys_sem_post(const char *name);
int64_t  sys_sem_close(const char *name);
int64_t  sys_pipe(uint64_t fds[2]);
int64_t  sys_close(uint64_t fd);
int64_t  sys_pipe_open(const char *name, uint64_t mode);
int64_t  sys_sem_wait_protected(const char *name);
int64_t  sys_sem_post_protected(const char *name);

#endif