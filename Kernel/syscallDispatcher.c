// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <syscallDispatcher.h>

typedef uint64_t (*SyscallHandler)(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5);

#define SYSCALL_ERROR ((uint64_t) -1)

static uint64_t sysRead(uint64_t fd, uint64_t buffer, uint64_t count, uint64_t a4, uint64_t a5){
    return (uint64_t) fdRead(getCurrentProcess(), fd, (char *)buffer, count);
}

static uint64_t sysWrite(uint64_t fd, uint64_t buffer, uint64_t count, uint64_t a4, uint64_t a5){
    return (uint64_t) fdWrite(getCurrentProcess(), fd, (const char *) buffer, count);
}

static uint64_t sysClearScreen(uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    terminalClear();
    return 0;
}

static uint64_t sysBackspace(uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    terminalBackspace();
    return 0;
}

static uint64_t sysSetCursorPosition(uint64_t column, uint64_t row, uint64_t a3, uint64_t a4, uint64_t a5){
    terminalSetCursorPosition(column, row);
    return 0;
}

static uint64_t sysSetCursorEnabled(uint64_t enabled, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    terminalSetCursorEnabled(enabled);
    return 0;
}

static uint64_t sysGetMsec(uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    return msec_elapsed();
}

static uint64_t sysMalloc(uint64_t size, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    return (uint64_t) userAlloc(getCurrentProcess(), size);
}

static uint64_t sysFree(uint64_t ptr, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    return (uint64_t) userFree(getCurrentProcess(), (void *)ptr);
}

static uint64_t sysMemStatus(uint64_t status, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    memoryStatus(kernelMemoryManager, (MemoryStatus *)status);
    return 0;
}

static uint64_t sysCreateProcess(uint64_t entry, uint64_t argc, uint64_t argv, uint64_t name, uint64_t io){
    return (uint64_t) createProcessWithIO((ProcessEntry) entry, argc, (char **) argv, (const char *) name, (const ProcessIO *) io);
}

static uint64_t sysExit(uint64_t returnValue, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    exitProcess((int64_t) returnValue);
    return 0;
}

static uint64_t sysGetPid(uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    return (uint64_t) getPid();
}

static uint64_t sysKill(uint64_t pid, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    if((pid_t) pid == SHELL_PID){
        return SYSCALL_ERROR;
    }
    return (uint64_t) killProcess((pid_t) pid);
}

static uint64_t sysKillTree(uint64_t pid, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    if((pid_t) pid == SHELL_PID){
        return SYSCALL_ERROR;
    }

    return (uint64_t) killProcessTree((pid_t) pid);
}

static uint64_t sysBlock(uint64_t pid, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    if((pid_t) pid == SHELL_PID){
        return SYSCALL_ERROR;
    }
    return (uint64_t) blockProcess((pid_t) pid);
}

static uint64_t sysUnblock(uint64_t pid, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    return (uint64_t) unblockProcess((pid_t) pid);
}

static uint64_t sysNice(uint64_t pid, uint64_t priority, uint64_t a3, uint64_t a4, uint64_t a5){
    if(priority > HIGHEST_PRIORITY || (pid_t) pid == SHELL_PID){
        return SYSCALL_ERROR;
    }
    return (uint64_t) setPriority((pid_t) pid, (uint8_t) priority);
}

static uint64_t sysYield(uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    yield();
    return 0;
}

static uint64_t sysWaitPid(uint64_t pid, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    return (uint64_t) waitPid((pid_t) pid);
}

static uint64_t sysWaitChildren(uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    waitChildren();
    return 0;
}

static uint64_t sysPs(uint64_t buffer, uint64_t maxCount, uint64_t a3, uint64_t a4, uint64_t a5){
    return getProcessList((ProcessInfo *) buffer, maxCount);
}

static uint64_t sysReapChild(uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    return (uint64_t) reapZombieChild();
}

static uint64_t sysSemOpen(uint64_t name, uint64_t initialValue, uint64_t a3, uint64_t a4, uint64_t a5){
    return (uint64_t) semOpen((const char *) name, initialValue);
}

static uint64_t sysSemWait(uint64_t name, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    return (uint64_t) semWait((const char *) name);
}

static uint64_t sysSemPost(uint64_t name, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    return (uint64_t) semPost((const char *) name);
}

static uint64_t sysSemWaitProtected(uint64_t name, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    return (uint64_t) semWaitProtected((const char *) name);
}

static uint64_t sysSemPostProtected(uint64_t name, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    return (uint64_t) semPostProtected((const char *) name);
}

static uint64_t sysSemClose(uint64_t name, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    return (uint64_t) semClose((const char *) name);
}

static uint64_t sysPipe(uint64_t fds, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    return (uint64_t) fdPipe(getCurrentProcess(), (uint64_t *) fds);
}

static uint64_t sysClose(uint64_t fd, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5){
    return (uint64_t) fdClose(getCurrentProcess(), fd);
}

static uint64_t sysPipeOpen(uint64_t name, uint64_t mode, uint64_t a3, uint64_t a4, uint64_t a5){
    FdType end = (mode == 0) ? FD_PIPE_READ : FD_PIPE_WRITE;
    return (uint64_t) fdOpenNamedPipe(getCurrentProcess(), (const char *) name, end); 
}

static const SyscallHandler syscallTable[] = {
    [SYS_READ] = sysRead,
    [SYS_WRITE] = sysWrite,
    [SYS_CLEAR_SCREEN] = sysClearScreen,
    [SYS_BACKSPACE] = sysBackspace,
    [SYS_SET_CURSOR_POSITION] = sysSetCursorPosition,
    [SYS_SET_CURSOR_ENABLED] = sysSetCursorEnabled,
    [SYS_GET_MSEC] = sysGetMsec,
    [SYS_MALLOC] = sysMalloc,
    [SYS_FREE] = sysFree,
    [SYS_MEM_STATUS] = sysMemStatus,
    [SYS_CREATE_PROCESS] = sysCreateProcess,
    [SYS_EXIT] = sysExit,
    [SYS_GETPID] = sysGetPid,
    [SYS_KILL] = sysKill,
    [SYS_KILL_TREE] = sysKillTree,
    [SYS_BLOCK] = sysBlock,
    [SYS_UNBLOCK] = sysUnblock,
    [SYS_NICE] = sysNice,
    [SYS_YIELD] = sysYield,
    [SYS_WAITPID] = sysWaitPid,
    [SYS_WAIT_CHILDREN] = sysWaitChildren,
    [SYS_PS] = sysPs,
    [SYS_REAP_CHILD] = sysReapChild,
    [SYS_SEM_OPEN] = sysSemOpen,
    [SYS_SEM_WAIT] = sysSemWait,
    [SYS_SEM_POST] = sysSemPost,
    [SYS_SEM_WAIT_PROTECTED] = sysSemWaitProtected,
    [SYS_SEM_POST_PROTECTED] = sysSemPostProtected,
    [SYS_SEM_CLOSE] = sysSemClose,
    [SYS_PIPE] = sysPipe,
    [SYS_CLOSE] = sysClose,
    [SYS_PIPE_OPEN] = sysPipeOpen,
};

#define SYSCALL_COUNT (sizeof(syscallTable) / sizeof(syscallTable[0]))

uint64_t syscallDispatcher(uint64_t arg1, uint64_t arg2, uint64_t arg3,
                           uint64_t arg4, uint64_t arg5, uint64_t sysID) {
    if(sysID >= SYSCALL_COUNT || syscallTable[sysID] == NULL){
        return SYSCALL_ERROR;
    }
    return syscallTable[sysID](arg1, arg2, arg3, arg4, arg5);
}