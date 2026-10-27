#include <syscallDispatcher.h>

uint64_t syscallDispatcher(uint64_t arg1, uint64_t arg2, uint64_t arg3,
                           uint64_t arg4, uint64_t arg5, uint64_t sysID) {
    switch (sysID) {
        case SYS_READ: 
            return (uint64_t) fdRead(getCurrentProcess(), arg1, (char *)arg2, arg3);
        /*{
            if (arg3 == 0 || getPid() != getForegroundPid()) {
                return 0;
            }

            char c = keyboardRead();
            if (c == KEYBOARD_EOF_MARKER) {
                return 0;
            }

            ((char *) arg2)[0] = c;
            return 1;
        }*/

        case SYS_WRITE: 
            return (uint64_t) fdWrite(getCurrentProcess(), arg1, (const char *) arg2, arg3);
        /*{
            const char * str = (const char *) arg2;

            for (uint64_t i = 0; i < arg3; i++) {
                terminalPutChar(str[i]);
            }

            return arg3;
        }*/

        case SYS_CLEAR_SCREEN:
            terminalClear();
            return 0;

        case SYS_BACKSPACE:
            terminalBackspace();
            return 0;

        case SYS_SET_CURSOR_POSITION:
            terminalSetCursorPosition(arg1, arg2);
            return 0;

        case SYS_SET_CURSOR_ENABLED:
            terminalSetCursorEnabled(arg1);
            return 0;

        case SYS_GET_MSEC:
            return msec_elapsed();

        case SYS_MALLOC:
            //return (uint64_t) allocMemory(kernelMemoryManager, arg1);
            return (uint64_t) userAlloc(getCurrentProcess(), arg1);

        case SYS_FREE:
            //freeMemory(kernelMemoryManager, (void *) arg1);   
            //return 0;
            return (uint64_t) userFree(getCurrentProcess(), (void *) arg1);

        case SYS_MEM_STATUS:
            memoryStatus(kernelMemoryManager, (MemoryStatus *) arg1);
            return 0;
        
        case SYS_CREATE_PROCESS: 
            return (uint64_t) createProcess((ProcessEntry) arg1, arg2, (char **) arg3, (const char *) arg4, DEFAULT_PRIORITY, (uint8_t) arg5);

        case SYS_EXIT:
            exitProcess((int64_t) arg1);
            return 0;

        case SYS_GETPID:
            return (uint64_t) getPid();

        case SYS_KILL:
            if ((pid_t) arg1 == SHELL_PID) {
                return (uint64_t) -1;
            }
            return (uint64_t) killProcess((pid_t) arg1);

        case SYS_BLOCK:
            if ((pid_t) arg1 == SHELL_PID) {
                return (uint64_t) -1;
            }
            return (uint64_t) blockProcess((pid_t) arg1);
        
        case SYS_UNBLOCK: 
            return (uint64_t) unblockProcess((pid_t) arg1);

        case SYS_NICE:
            return (uint64_t) setPriority((pid_t) arg1, (uint8_t) arg2);

        case SYS_YIELD:
            yield();
            return 0;

        case SYS_WAITPID:
            return (uint64_t) waitPid((pid_t) arg1);

        case SYS_WAIT_CHILDREN:
            waitChildren();
            return 0;

        case SYS_PS:
            return getProcessList((ProcessInfo *) arg1, arg2);

        case SYS_REAP_CHILD:
            return (uint64_t) reapZombieChild();
        
        case SYS_SEM_OPEN:
            return (uint64_t) semOpen((const char *) arg1, arg2);

        case SYS_SEM_WAIT:
            return (uint64_t) semWait((const char *) arg1);

        case SYS_SEM_POST:
            return (uint64_t) semPost((const char *) arg1);

        case SYS_SEM_CLOSE:
            return (uint64_t) semClose((const char *) arg1);
        
        default:
            return 0;
    }
}