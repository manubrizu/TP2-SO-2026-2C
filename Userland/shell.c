#include <shell.h>

static void cmdHelp(void);
static void cmdClear(void);
static void cmdAbout(void);
static void cmdTime(void);
static void cmdFontPlus(void);
static void cmdFontMinus(void);
static void cmdRegs(void);
static void cmdPacman(void);
static void cmdCracker(void);
static void cmdDivZero(void);
static void cmdInvalidOpcode(void);

static const CMD commands[] = {
    { "help",           cmdHelp          },
    { "clear",          cmdClear         },
    { "about",          cmdAbout         },
    { "time",           cmdTime          },
    { "fontplus",       cmdFontPlus      },
    { "fontminus",      cmdFontMinus     },
    { "regs",           cmdRegs          },
    { "pacman",         cmdPacman        },
    { "cracker",        cmdCracker       },
    { "divzero",        cmdDivZero       },
    { "invalidopcode",  cmdInvalidOpcode }
};

static void cmdHelp(void) {
    printf("Available commands:\n");

    for (uint64_t i = 0 ; i < CMD_SIZE ; i++) {
        printf(" - ");
        printf(commands[i].name);
        putChar('\n');
    }

    printf("\nPress F1 to capture a register snapshot.\n");
    printf("Run regs to display the last captured snapshot.\n");
}


static void cmdClear(void) {
    clearScreen();
}

static void cmdAbout(void) {
    clearScreen();

    printf("============================================================\n");
    printf("                            ARQUI                           \n");
    printf("============================================================\n");
    printf("\n");
    printf("  TPE 2026 1C - Arquitectura de Computadoras\n");
    printf("\n");
    printf("------------------------------------------------------------\n");
    printf("                         INTEGRANTES                        \n");
    printf("------------------------------------------------------------\n");
    printf("\n");
    printf("  Nombre y Apellido                 Legajo\n");
    printf("  ----------------------------------------------------------\n");
    printf("  Manuel Brizuela                   66927\n");
    printf("  Milagros Chayer                   66861\n");
    printf("  Valentina Massera                 66868\n");
    printf("\n");
    printf("  Press q to return to shell.\n");

    while (getChar() != 'q');

    clearScreen();
}

static void cmdTime(void) {
    displayClock();
}

static void cmdFontPlus(void){
   setFontPlus();
}

static void cmdFontMinus(void){
   setFontMinus();
}

static void cmdRegs(void){
    displayRegisters();
}

static void cmdPacman(void){
    setCursorEnabled(0);
    pacmanMenu();
    setCursorEnabled(1);
}

static void cmdCracker(void){
    crackerMenu();
}

static void cmdDivZero(void) {
    __asm__ volatile (
        "mov $1, %%rax\n\t"
        "xor %%rdx, %%rdx\n\t"
        "xor %%rcx, %%rcx\n\t"
        "div %%rcx\n\t"
        :
        :
        : "rax", "rcx", "rdx"
    );
}

static void cmdInvalidOpcode(void) {
    __asm__ volatile ("ud2");
}


static commandFunction findCommand(const char* command) {
    for (uint64_t i = 0 ; i < CMD_SIZE ; i++) {
        if (strcmp(command, commands[i].name) == 0) {
            return commands[i].function;
        }
    }

    return 0;
}

static void executeCommand(const char* command) {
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

    printf("\x02\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x01\n");
    printf("\x06                                                      \x06\n");
    printf("\x06    /$$$$$$  /$$$$$$$   /$$$$$$  /$$   /$$ /$$$$$$    \x06\n");
    printf("\x06   /$$__  $$| $$__  $$ /$$__  $$| $$  | $$|_  $$_/    \x06\n");
    printf("\x06  | $$  \\ $$| $$  \\ $$| $$  \\ $$| $$  | $$  | $$      \x06\n");
    printf("\x06  | $$$$$$$$| $$$$$$$/| $$  | $$| $$  | $$  | $$      \x06\n");
    printf("\x06  | $$__  $$| $$__  $$| $$  | $$| $$  | $$  | $$      \x06\n");
    printf("\x06  | $$  | $$| $$  \\ $$| $$/$$ $$| $$  | $$  | $$      \x06\n");
    printf("\x06  | $$  | $$| $$  | $$|  $$$$$$/|  $$$$$$/ /$$$$$$    \x06\n");
    printf("\x06  |__/  |__/|__/  |__/ \\____ $$$ \\______/ |______/    \x06\n");
    printf("\x06                            \\__/                      \x06\n");
    printf("\x06                                                      \x06\n");
    printf("\x06    \"Focus beats talent when talent doesn't focus.\"   \x06\n");
    printf("\x04\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x05\x03\n");
    printf("\n");
    printf("Type 'help' for available commands.\n");
    printf("Use  'about' to display project information.\n\n");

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