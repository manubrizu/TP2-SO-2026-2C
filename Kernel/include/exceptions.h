#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdint.h>
#include <registers.h>
#include <terminal.h>
#include <keyboard.h>
#include <interrupts.h>

#define ZERO_EXCEPTION_ID           0
#define INVALID_OPCODE_EXCEPTION_ID 6

void exceptionDispatcher(uint64_t exception);

#endif 