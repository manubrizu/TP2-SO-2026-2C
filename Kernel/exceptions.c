// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <exceptions.h>
#include <process.h>

void exceptionDispatcher(uint64_t exception) {

    terminalWrite("KERNEL EXCEPTION\n");
    terminalWrite("----------------\n");

    if (exception == ZERO_EXCEPTION_ID) {
        terminalWrite("DIVISION ERROR (#DE) - VECTOR 0x00\n\n");
    } 
	else if (exception == INVALID_OPCODE_EXCEPTION_ID) {
        terminalWrite("INVALID OPCODE (#UD) - VECTOR 0x06\n\n");
    } 
	else {
        terminalWrite("UNKNOWN EXCEPTION\n\n");
    }

    printRegisters(&exceptionRegs);

    pid_t pid = getPid();
    if (pid == IDLE_PID || pid == SHELL_PID) {
        terminalWrite("Excepcion en un proceso del sistema. Sistema detenido.\n");
        while (1) {
            __asm__ volatile ("cli; hlt");
        }
    }
    killProcessImmediate(pid);
}