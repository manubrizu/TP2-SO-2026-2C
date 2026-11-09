// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include <MemoryManager.h>
#include <userMemory.h>

#define ALLOCATION_MAGIC 0x55534552414C4C43ULL //"USERALLC"
#define KERNEL_RESERVE (4UL * 1024 * 1024) // 4 MB que los procesos de usuario no pueden tomar

// 32 bytes, el puntero sigue alineado a 16
typedef struct UserAllocation {
	struct UserAllocation *prev;
	struct UserAllocation *next;
	pid_t owner;
	uint64_t magic;
} UserAllocation;

void *userAlloc(PCB *owner, uint64_t size) {
	if (size == 0 || size > UINT64_MAX - sizeof(UserAllocation)) {
		return NULL;
	}

	UserAllocation *node = allocMemory(kernelMemoryManager, sizeof(UserAllocation) + size);
	if (node == NULL) {
		return NULL;
	}

	MemoryStatus status;
	memoryStatus(kernelMemoryManager, &status);
	if (status.free < KERNEL_RESERVE || status.largestFree < STACK_SIZE) {
		freeMemory(kernelMemoryManager, node);
		return NULL;
	}

	node->owner = owner->pid;
	node->magic = ALLOCATION_MAGIC;
	node->prev = NULL;
	node->next = owner->allocations;
	if (owner->allocations != NULL) {
		owner->allocations->prev = node;
	}
	owner->allocations = node;

	return node + 1; // el usuario recibe lo que viene despues del nodo
}

int64_t userFree(PCB *owner, void *ptr) {
	if (ptr == NULL) {
		return 0;
	}

	UserAllocation *node = (UserAllocation *) ptr - 1;
	if (node->magic != ALLOCATION_MAGIC || node->owner != owner->pid) {
		return -1; // puntero invalido o de otro proceso, o ya liberado
	}

	if (node->prev != NULL) {
		node->prev->next = node->next;
	}
	else {
		owner->allocations = node->next;
	}

	if (node->next != NULL) {
		node->next->prev = node->prev;
	}

	node->magic = 0;
	freeMemory(kernelMemoryManager, node);
	return 0;
}

void userFreeAll(PCB *owner) {
	UserAllocation *node = owner->allocations;
	while (node != NULL) {
		UserAllocation *next = node->next;
		node->magic = 0;
		freeMemory(kernelMemoryManager, node);
		node = next;
	}
	owner->allocations = NULL;
}