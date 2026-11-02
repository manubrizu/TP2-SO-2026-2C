// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <registers.h>

REGS exceptionRegs;

static void printHex(uint64_t value) {
    static const char digits[] = "0123456789ABCDEF";

    terminalWrite("0x");

    for (int shift = 60; shift >= 0; shift -= 4) {
        terminalPutChar(digits[(value >> shift) & 0xF]);
    }
}

static void printRegister(const char * name, uint64_t value) {
    terminalWrite(name);
    terminalWrite(": ");
    printHex(value);
    terminalPutChar('\n');
}

void printRegisters(const REGS* regs) {

    printRegister("RAX", regs->rax);
    printRegister("RBX", regs->rbx);
    printRegister("RCX", regs->rcx);
    printRegister("RDX", regs->rdx);

    terminalPutChar('\n');

    printRegister("RSI", regs->rsi);
    printRegister("RDI", regs->rdi);
    printRegister("RBP", regs->rbp);
    printRegister("RSP", regs->rsp);

    terminalPutChar('\n');

    printRegister("R8 ", regs->r8);
    printRegister("R9 ", regs->r9);
    printRegister("R10", regs->r10);
    printRegister("R11", regs->r11);
    printRegister("R12", regs->r12);
    printRegister("R13", regs->r13);
    printRegister("R14", regs->r14);
    printRegister("R15", regs->r15);

    terminalPutChar('\n');
    
    printRegister("RIP   ",    regs->rip);
    printRegister("CS    ",     regs->cs);
    printRegister("RFLAGS", regs->rflags);
}