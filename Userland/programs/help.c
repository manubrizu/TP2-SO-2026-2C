// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <programs.h>
#include <stdio.h>

static void printCategory(ProgramCategory category) {
	uint64_t count;
	const Program *programs = getPrograms(&count);
	for (uint64_t i = 0; i < count; i++) {
		if (programs[i].category == category) {
			printf("  %s\n", programs[i].description);
		}
	}
}

uint64_t help(uint64_t argc, char *argv[]) {
	printf("Comandos disponibles:\n");
	printCategory(PROGRAM_COMMAND);
	printf("\nTests de la catedra:\n");
	printCategory(PROGRAM_TEST);
	printf("\nAgregar '&' al final para ejecutar en background.\n");
	printf("Usar '|' entre dos comandos para conectarlos con un pipe (ej: cat | wc).\n");
	return 0;
}