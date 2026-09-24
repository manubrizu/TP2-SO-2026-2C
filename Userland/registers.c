#include <registers.h>

static void printRegister(const char* name, uint64_t value) {
    printf(name);
    printf(": ");
    printHex(value);
    putChar('\n');
}

void displayRegisters(void) {
    REGS regs;

    if (!sys_get_regs(&regs)) {
        printf("No register snapshot saved.\n");
        printf("Press F1 at any moment and then run regs.\n");
        return;
    }

    clearScreen();

    printf("REGISTER SNAPSHOT - CAPTURED WITH F1\n");
    printf("-----------------------------------\n");

    printRegister("RAX", regs.rax);
    printRegister("RBX", regs.rbx);
    printRegister("RCX", regs.rcx);
    printRegister("RDX", regs.rdx);

    printf("\n");

    printRegister("RSI", regs.rsi);
    printRegister("RDI", regs.rdi);
    printRegister("RBP", regs.rbp);
    printRegister("RSP", regs.rsp);

    printf("\n");

    printRegister("R8 ", regs.r8);
    printRegister("R9 ", regs.r9);
    printRegister("R10", regs.r10);
    printRegister("R11", regs.r11);
    printRegister("R12", regs.r12);
    printRegister("R13", regs.r13);
    printRegister("R14", regs.r14);
    printRegister("R15", regs.r15);

    printf("\n");
    
    printRegister("RIP", regs.rip);
    printRegister("CS", regs.cs);
    printRegister("RFLAGS", regs.rflags);

    printf("\nPress q to return.\n");

    while (getChar() != 'q');

    clearScreen();
}