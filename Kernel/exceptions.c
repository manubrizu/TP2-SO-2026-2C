#include <exceptions.h>

static void clearKeyboardBuffer(void) {
    while (keyboardReadChar() != 0);
}

void exceptionDispatcher(uint64_t exception) {
    terminalClear();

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

    terminalPutChar('\n');
    terminalWrite("Press q to return to shell.\n");

    clearKeyboardBuffer();

    _sti();

    while (keyboardGetChar() != 'q');

    terminalClear();
}