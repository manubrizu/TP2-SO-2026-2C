#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <interrupts.h>
#include <keyboard.h>
#include <registers.h>
#include <stdint.h>
#include <terminal.h>

#define ZERO_EXCEPTION_ID 0
#define INVALID_OPCODE_EXCEPTION_ID 6

void exceptionDispatcher(uint64_t exception);

#endif