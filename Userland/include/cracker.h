#ifndef CRACKER_H
#define CRACKER_H

#include <syscalls.h>
#include <stdio.h>
#include <stdint.h>
#include <libString.h>
#include <clock.h>

#define MAX_SUPPORTED_KEY_LENGTH 5

void crackerMenu(void);
void runCracker(void);

#endif