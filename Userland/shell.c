#include <shell.h>
#include <syscalls.h>
#include <programs.h>

#define MAX_ARGS 16


static uint64_t parseArgs(char *line, char *argv[], uint64_t maxArgs){
    uint64_t argc = 0;
    while(*line != 0 && argc < MAX_ARGS){
        while(*line == ' '){
            *line++ = 0;
        }
        if(*line == 0){
            break;
        }
        argv[argc++] = line;
        while(*line != 0 && *line != ' '){
            line++;
        }
    }
    return argc;
}

static void executeCommand(char *line) {
    char *argv[MAX_ARGS];
        
    uint64_t argc = parseArgs(line, argv, MAX_ARGS);
    if(argc == 0){
        return;
    }

    int background = (strcmp((argv[argc - 1]), "&") == 0);
    if(background){
        argc--;
    }

    const Program *program = findProgram(argv[0]);
    if(program == NULL || program->category == PROGRAM_HIDDEN){
        printf("command not found: %s\n", argv[0]);
        return;   
    }

    //TEMPORAL
    ProcessIO io = { !background, INHERIT_FD, INHERIT_FD };
    int64_t pid = sys_create_process(program->entry, argc - 1, &argv[1], argv[0], &io);
    
    if(pid < 0){
        printf("No se pudo crear el proceso\n");
        return;
    }

    if(background){
        printf("[%d]\n", (int) pid);
    }
    else{
        sys_waitpid(pid);
    }
}

static void reapBackground(void){
    int64_t pid;
    while((pid = sys_reap_child()) != -1){
        printf("[%d] terminado\n", (int) pid);
    }
}

void shellStart(void) {
    char command[MAX_COMMAND_LENGTH];

    clearScreen();
    printf("TPE Sistemas Operativos\n");
    printf("Type 'help' for available commands.\n\n");

    while (1) {
        reapBackground();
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