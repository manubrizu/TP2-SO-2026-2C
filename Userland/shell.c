// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <shell.h>
#include <syscalls.h>
#include <programs.h>

#define MAX_ARGS 16

typedef struct {
    const Program *program;
    uint64_t argc;
    char *argv[MAX_ARGS];
} Command;

static int isBlank(const char *line){
    while(*line == ' '){
        line++;
    }
    return *line == 0;
}

//Corta la linea en el |, line queda con el lado izq y *right con el der
//Sin | *right queda en NULL, devuelve -1 si hay mas de un |
static int splitPipe(char *line, char **right){
    *right = NULL;
    for(char *c = line; *c != 0; c++){
        if(*c != '|'){
            continue;
        }
        if(*right != NULL){
            return -1;
        }
        *c = 0;
        *right = c + 1;
    }
    return 0;
}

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

static int parseCommand(char *text, Command *cmd, int *background){
    cmd->argc = parseArgs(text, cmd->argv, MAX_ARGS);

    *background = (cmd->argc > 0 && strcmp(cmd->argv[cmd->argc - 1], "&") == 0);
    if(*background){
        cmd->argc--;
    }

    if(cmd->argc == 0){
        printf("sintaxis invalida\n");
        return -1;
    }

    cmd->program = findProgram(cmd->argv[0]);
    if(cmd->program == NULL || cmd->program->category == PROGRAM_HIDDEN){
        printf("command not found: %s\n", cmd->argv[0]);
        return -1;
    }
    return 0;
}

static int64_t launch(Command *cmd, int foreground, int64_t stdinFd, int64_t stdoutFd){
    ProcessIO io = { foreground, stdinFd, stdoutFd };
    return sys_create_process(cmd->program->entry, cmd->argc - 1, &cmd->argv[1], cmd->argv[0], &io);
}

static void runSingle(Command *cmd, int background){
    int64_t pid = launch(cmd, !background, INHERIT_FD, INHERIT_FD);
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

static void runPipeline(Command *left, Command *right, int background){
    uint64_t fds[2];
    if(sys_pipe(fds) != 0){
        printf("No se pudo crear el pipe\n");
        return;
    }

    int64_t leftPid = launch(left, !background, INHERIT_FD, (int64_t) fds[1]);
    int64_t rightPid = (leftPid < 0) ? -1 : launch(right, !background, (int64_t) fds[0], INHERIT_FD);

    sys_close(fds[0]);
    sys_close(fds[1]);

    if(leftPid < 0 || rightPid < 0){
        printf("No se pudo crear el proceso\n");
        if(leftPid >= 0){
            sys_kill(leftPid);
            sys_waitpid(leftPid);
        }
        return;
    }

    if(background){
        printf("[%d] [%d]\n", (int) leftPid, (int) rightPid);
        return;
    }

    sys_waitpid(leftPid);
    sys_waitpid(rightPid);
}

static void executeCommand(char *line) {
    if(isBlank(line)){
        return;
    }
     
    char *rightText;
    if(splitPipe(line, &rightText) != 0){
        printf("solo se admite un pipe\n");
        return;
    }

    Command left;
    int background;
    if(parseCommand(line, &left, &background) != 0){
        return;
    }

    if(rightText == NULL){
        runSingle(&left, background);
        return;
    }

    if(background){
        printf("'&' va al final del comando\n");
        return;
    }

    Command right;
    if(parseCommand(rightText, &right, &background) != 0){
        return;
    }

    runPipeline(&left, &right, background);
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