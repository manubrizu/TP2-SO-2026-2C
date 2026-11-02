// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <programs.h>
#include <stdio.h>

#define DEFAULT_TIMES 5
#define READ_CHUNK    64

static uint64_t pipeChild(uint64_t argc, char *argv[]) {
    printf("hola desde el hijo\n");     // va al pipe, no a la pantalla
    return 0;
}

uint64_t pipetest(uint64_t argc, char *argv[]) {
    uint64_t p[2];
    char buf[16];

    if (sys_pipe(p) != 0) { printf("pipe: ERROR\n"); return -1; }
    printf("fds: %d %d\n", (int) p[0], (int) p[1]);                       // 3 4

    printf("write: %d\n", (int) sys_write(p[1], "hola", 4));              // 4
    int64_t n = sys_read(p[0], buf, sizeof(buf));
    buf[n > 0 ? n : 0] = 0;
    printf("read: %d '%s'\n", (int) n, buf);                              // 4 'hola'

    sys_close(p[1]);
    printf("read sin escritores: %d\n", (int) sys_read(p[0], buf, 16));   // 0 (EOF)
    sys_close(p[0]);

    sys_pipe(p);
    sys_close(p[0]);
    printf("write sin lectores: %d\n", (int) sys_write(p[1], "x", 1));    // -1
    sys_close(p[1]);

    printf("write en fd de lectura: %d\n", (int) sys_write(0, "x", 1));   // -1
    
    
     // Redirección: el stdout del hijo es el extremo de escritura del pipe
    sys_pipe(p);
    ProcessIO io = { 0, INHERIT_FD, (int64_t) p[1] };
    int64_t pid = sys_create_process(pipeChild, 0, NULL, "pipe_child", &io);
    printf("hijo: %d\n", (int) pid);
    sys_close(p[1]);     // si no lo cierro, nunca llega el EOF

    printf("leido del hijo: '");
    while ((n = sys_read(p[0], buf, sizeof(buf) - 1)) > 0) {
        buf[n] = 0;
        printf("%s", buf);
    }
    printf("' (fin: %d)\n", (int) n);   // 0 = EOF: el hijo terminó y cerró su extremo
    sys_close(p[0]);
    sys_waitpid(pid);

    // Validación: un extremo de escritura no puede ser stdin
    sys_pipe(p);
    ProcessIO bad = { 0, (int64_t) p[1], INHERIT_FD };
    printf("stdin invalido: %d\n", (int) sys_create_process(pipeChild, 0, NULL, "bad", &bad));   // -1
    sys_close(p[0]);
    sys_close(p[1]);
    
    return 0;
}

//pipe_writer <nombre> <texto> [veces]: escribe el texto (con \n) en el pipe con nombre
uint64_t pipe_writer(uint64_t argc, char *argv[]){
    uint64_t times = DEFAULT_TIMES;
    if (argc < 2 || argc > 3 || (argc == 3 && (!parseUint(argv[2], &times) || times == 0))) {
        printf("uso: pipe_writer <nombre> <texto> [veces]\n");
        return -1;
    }

    int64_t fd = sys_pipe_open(argv[0], PIPE_WRITE);   //bloquea hasta que haya un lector
    if (fd < 0) {
        printf("pipe_writer: no se pudo abrir '%s'\n", argv[0]);
        return -1;
    }

    uint64_t length = strlen(argv[1]);
    for (uint64_t i = 0; i < times; i++) {
        if (sys_write(fd, argv[1], length) < 0 || sys_write(fd, "\n", 1) < 0) {
            printf("pipe_writer: no quedan lectores\n");
            sys_close(fd);
            return -1;
        }
    }

    sys_close(fd);   //el lector recibe EOF
    return 0;
}

//pipe_reader <nombre>: imprime todo lo que llega por el pipe con nombre hasta EOF
uint64_t pipe_reader(uint64_t argc, char *argv[]) {
    if (argc != 1) {
        printf("uso: pipe_reader <nombre>\n");
        return -1;
    }

    int64_t fd = sys_pipe_open(argv[0], PIPE_READ);    //bloquea hasta que haya un escritor
    if (fd < 0) {
        printf("pipe_reader: no se pudo abrir '%s'\n", argv[0]);
        return -1;
    }

    char buffer[READ_CHUNK];
    int64_t n;
    while ((n = sys_read(fd, buffer, READ_CHUNK)) > 0) {
        sys_write(1, buffer, n);   //por STDOUT para que también funcione con | o en background
    }

    sys_close(fd);
    return 0;
}