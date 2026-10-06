#include <syscallDispatcher.h>
#include <kernelMemory.h>

uint64_t syscallDispatcher(uint64_t arg1, uint64_t arg2, uint64_t arg3,
                           uint64_t arg4, uint64_t arg5, uint64_t sysID) {
    switch (sysID) {
        case SYS_READ: {
            char c = keyboardReadChar();

            if (c == 0 || arg3 == 0) {
                return 0;
            }

            ((char *) arg2)[0] = c;
            return 1;
        }

        case SYS_WRITE: {
            const char * str = (const char *) arg2;

            for (uint64_t i = 0; i < arg3; i++) {
                terminalPutChar(str[i]);
            }

            return arg3;
        }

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
            return (uint64_t) allocMemory(kernelMemoryManager, arg1);

        case SYS_FREE:
            freeMemory(kernelMemoryManager, (void *) arg1);   
            return 0;

        case SYS_MEM_STATUS:
            memoryStatus(kernelMemoryManager, (MemoryStatus *) arg1);
            return 0;
        
        default:
            return 0;
    }
}