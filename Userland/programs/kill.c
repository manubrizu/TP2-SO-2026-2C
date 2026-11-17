// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <programs.h>
#include <stdio.h>

uint64_t kill(uint64_t argc, char *argv[]) {
	uint64_t pid;
	if (argc < 1) {
		printf("uso: kill <pid> [pid ...]\n");
		return -1;
	}
	for (uint64_t i = 0; i < argc; i++) {
		if (!parseUint(argv[i], &pid)) {
			printf("uso: kill <pid> [pid ...]\n");
			return -1;
		}
	}
	int64_t res = 0;
	for (uint64_t i = 0; i < argc; i++) {
		parseUint(argv[i], &pid);
		if (sys_kill((int64_t) pid) < 0) {
			printf("kill: no se pudo matar el proceso %d\n", (int) pid);
			res = -1;
		}
	}
	return res;
}

uint64_t killtree(uint64_t argc, char *argv[]) {
	uint64_t pid;

	if (argc != 1 || !parseUint(argv[0], &pid)) {
		printf("uso: killtree <pid>\n");
		return -1;
	}

	if (sys_kill_tree((int64_t) pid) < 0) {
		printf("killtree: no se pudo matar el proceso %d\n", (int) pid);
		return -1;
	}

	return 0;
}