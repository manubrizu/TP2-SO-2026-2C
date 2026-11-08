// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <programs.h>
#include <stdio.h>
#include <libString.h>

#include "test_util.h"

#define EMPTY_SEM   "mvar_empty"
#define FULL_SEM    "mvar_full"
#define MAX_ACTORS  26          // una letra por escritor

#define MIN_WAIT_MS 100
#define MAX_WAIT_MS 1000

static volatile char mvarValue = 0;

static void randWait(void) {
    uint64_t waitTime = MIN_WAIT_MS + GetUniform(MAX_WAIT_MS - MIN_WAIT_MS + 1);
    uint64_t start = sys_get_msec();

    while (sys_get_msec() - start < waitTime) {
    }
}

static int openSemaphores(void) {
    return sys_sem_open(EMPTY_SEM, 1) == 0 && sys_sem_open(FULL_SEM, 0) == 0;
}

static uint64_t writer(uint64_t argc, char *argv[]) {
    uint64_t id;
    if (argc != 1 || !parseUint(argv[0], &id)) {
        return -1;
    }
    if (!openSemaphores()) {
        printf("mvar: no se pudieron abrir los semaforos\n");
        return -1;
    }

    char letter = (char) ('A' + id % MAX_ACTORS);
    while (1) {
        randWait();
        if (sys_sem_wait_protected(EMPTY_SEM) != 0) {
            return -1;
        }
        mvarValue = letter;
        if (sys_sem_post_protected(FULL_SEM) != 0) {
            return -1;
        }
    }
    return 0;
}

static uint64_t reader(uint64_t argc, char *argv[]) {
    uint64_t id;
    if (argc != 1 || !parseUint(argv[0], &id)) {
        return -1;
    }
    if (!openSemaphores()) {
        printf("mvar: no se pudieron abrir los semaforos\n");
        return -1;
    }

    while (1) {
        randWait();
        if (sys_sem_wait_protected(FULL_SEM) != 0) {
            return -1;
        }
        char value = mvarValue;
        mvarValue = 0;
        printf("R%d:%c ", (int) id, value);
        if (sys_sem_post_protected(EMPTY_SEM) != 0) {
            return -1;
        }
    }
    return 0;
}

// Arma "prefijo" + numero en dest (el numero tiene como mucho dos digitos)
static void buildName(char *dest, const char *prefix, uint64_t number) {
    uint64_t i = 0;
    for (; prefix[i] != 0; i++) {
        dest[i] = prefix[i];
    }
    if (number >= 10) {
        dest[i++] = (char) ('0' + number / 10);
    }
    dest[i++] = (char) ('0' + number % 10);
    dest[i] = 0;
}

static void killAll(int64_t *pids, uint64_t count) {
    for (uint64_t i = 0; i < count; i++) {
        sys_kill(pids[i]);
    }
}

uint64_t mvar(uint64_t argc, char *argv[]) {
    uint64_t writers, readers;
    if (argc != 2 || !parseUint(argv[0], &writers) || !parseUint(argv[1], &readers)
        || writers == 0 || readers == 0 || writers > MAX_ACTORS || readers > MAX_ACTORS) {
        printf("uso: mvar <escritores 1-%d> <lectores 1-%d>\n", MAX_ACTORS, MAX_ACTORS);
        return -1;
    }

    int64_t pids[2 * MAX_ACTORS];
    uint64_t created = 0;
    char idString[4];
    char name[16];

    for (uint64_t i = 0; i < writers; i++) {
        buildName(idString, "", i);
        buildName(name, "writer_", i);
        char *args[] = { idString, NULL };
        int64_t pid = sys_create_process(writer, 1, args, name, NULL);
        if (pid < 0) {
            printf("mvar: no se pudo crear el escritor %d\n", (int) i);
            killAll(pids, created);
            return -1;
        }
        pids[created++] = pid;
    }

    for (uint64_t i = 1; i <= readers; i++) {
        buildName(idString, "", i);
        buildName(name, "reader_", i);
        char *args[] = { idString, NULL };
        int64_t pid = sys_create_process(reader, 1, args, name, NULL);
        if (pid < 0) {
            printf("mvar: no se pudo crear el lector %d\n", (int) i);
            killAll(pids, created);
            return -1;
        }
        pids[created++] = pid;
    }

    return 0;   // termina enseguida, los hijos siguen corriendo en background
}