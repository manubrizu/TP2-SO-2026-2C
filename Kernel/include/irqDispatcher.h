#ifndef IRQ_DISPATCHER_H
#define IRQ_DISPATCHER_H

#include <stdint.h>
#include <time.h>
#include <keyboard.h>

void irqDispatcher(uint64_t irq);

#endif 