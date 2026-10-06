MM ?= mm
export MM

DOCKER_IMAGE = agodio/itba-so-multiarch:3.1
CONTAINER    = so-tpe2

# ---------- Compilación ----------

all: toolchain bootloader kernel userland image

buddy:
	$(MAKE) MM=buddy

toolchain:
	$(MAKE) -C Toolchain

bootloader:
	$(MAKE) -C Bootloader all

kernel: mm-stamp
	$(MAKE) -C Kernel all

userland:
	$(MAKE) -C Userland all

image: toolchain kernel bootloader userland
	$(MAKE) -C Image all

# Si el memory manager cambió desde el último build, recompila el kernel entero
mm-stamp:
	@if [ ! -f Kernel/.mm-$(MM) ]; then \
		$(MAKE) -C Kernel clean; \
		rm -f Kernel/.mm-*; \
		touch Kernel/.mm-$(MM); \
	fi

clean:
	$(MAKE) -C Toolchain clean
	$(MAKE) -C Bootloader clean
	$(MAKE) -C Image clean
	$(MAKE) -C Kernel clean
	$(MAKE) -C Userland clean
	rm -f Kernel/.mm-*

# ---------- Docker ----------

docker-pull:
	docker pull $(DOCKER_IMAGE)

docker-up:
	docker run -d -it --name $(CONTAINER) \
		-v "$(CURDIR):/root" -u $(shell id -u):$(shell id -g) \
		-v /etc/passwd:/etc/passwd:ro -v /etc/group:/etc/group:ro \
		-e XDG_CACHE_HOME=/tmp \
		$(DOCKER_IMAGE) bash

docker-down:
	docker rm -f $(CONTAINER)

docker-shell:
	docker exec -it $(CONTAINER) bash

docker-build:
	./compile.sh

docker-build-buddy:
	./compile.sh buddy

docker-clean:
	docker exec -it $(CONTAINER) make -C /root clean

# ---------- Ejecución ----------

mm-native:
	gcc -std=c99 -Wall -Wextra -g -O0 -fsanitize=address,undefined \
	    -I Kernel/include \
	    -o /tmp/mm_native Kernel/memory/$(MM).c Kernel/memory/MemoryManagerTest.c
	/tmp/mm_native

mm-debug:
	gcc -std=c99 -Wall -Wextra -g -O0 \
	    -I Kernel/include \
	    -o /tmp/mm_native Kernel/memory/$(MM).c Kernel/memory/MemoryManagerTest.c
	gdb /tmp/mm_native

run:
	qemu-system-x86_64 -hda Image/x64BareBonesImage.qcow2 -m 512

run-debug:
	qemu-system-x86_64 -hda Image/x64BareBonesImage.qcow2 -m 512 -s -S

run-int:
	qemu-system-x86_64 -hda Image/x64BareBonesImage.qcow2 -m 512 -d int 2>&1 | grep "v="

debug:
	gdb -x debug.gdb

.PHONY: all buddy toolchain bootloader kernel userland image mm-stamp clean \
        docker-pull docker-up docker-down docker-shell docker-build \
        docker-build-buddy docker-clean test-mm debug-mm run run-debug debug