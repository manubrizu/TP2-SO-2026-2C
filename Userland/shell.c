#include <shell.h>

static void cmdHelp(void);
static void cmdClear(void);
static void cmdDivZero(void);
static void cmdInvalidOpcode(void);

static const CMD commands[] = {
    { "help",          cmdHelp          },
    { "clear",         cmdClear         },
    { "divzero",       cmdDivZero       },
    { "invalidopcode", cmdInvalidOpcode }
};

static void cmdHelp(void) {
    printf("Available commands:\n");

    for (uint64_t i = 0; i < CMD_SIZE; i++) {
        printf(" - ");
        printf(commands[i].name);
        putChar('\n');
    }
}

static void cmdClear(void) {
    clearScreen();
}

static void cmdDivZero(void) {
    __asm__ volatile (
        "mov $1, %%rax\n\t"
        "xor %%rdx, %%rdx\n\t"
        "xor %%rcx, %%rcx\n\t"
        "div %%rcx\n\t"
        : : : "rax", "rcx", "rdx"
    );
}

static void cmdInvalidOpcode(void) {
    __asm__ volatile ("ud2");
}

static commandFunction findCommand(const char * command) {
    for (uint64_t i = 0; i < CMD_SIZE; i++) {
        if (strcmp(command, commands[i].name) == 0) {
            return commands[i].function;
        }
    }

    return 0;
}

static void executeCommand(const char * command) {
    if (command[0] == 0) {
        return;
    }

    commandFunction function = findCommand(command);

    if (function != 0) {
        function();
        return;
    }

    printf("command not found: ");
    printf(command);
    putChar('\n');
}

void shellStart(void) {
    char command[MAX_COMMAND_LENGTH];

    clearScreen();
    printf("TPE Sistemas Operativos\n");
    printf("Type 'help' for available commands.\n\n");

    while (1) {
        printf(PROMPT);
        readLine(command, MAX_COMMAND_LENGTH);
        executeCommand(command);
    }
}

int main(void) {
    shellStart();
    while (1);
    return 0;
}