#ifndef IRQ_DISPATCHER_H
#define IRQ_DISPATCHER_H

#include <keyboard.h>
#include <stdint.h>
#include <time.h>

void irqDispatcher(uint64_t irq);

#endif