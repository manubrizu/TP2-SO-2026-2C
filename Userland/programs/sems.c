// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <programs.h>
#include <stdio.h>

#define MAX_SEMAPHORES 64
#define NAME_WIDTH 16

uint64_t sems(uint64_t argc, char *argv[]) {
    SemInfo *list = sys_malloc(MAX_SEMAPHORES * sizeof(SemInfo));
    if (list == NULL) {
		printf("sems: sin memoria\n");
		return -1;
	}

    uint64_t count = sys_sem_info(list);
	printf("NOMBRE          VALOR  APERTURAS  ESPERANDO\n");
	for (uint64_t i = 0; i < count; i++) {
		printf("%s", list[i].name);
		for (uint64_t j = strlen(list[i].name); j < NAME_WIDTH; j++) {
			printf(" ");
		}
		printf("%d      %d          %d\n", (int) list[i].value, (int) list[i].openCount, (int) list[i].queueCount);
	}


    sys_free(list);
	return 0;
}