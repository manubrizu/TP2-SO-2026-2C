include Makefile.inc

KERNEL = kernel.bin

MM ?= mm

ifeq ($(MM),buddy)
GCCFLAGS += -DUSE_BUDDY
endif

SOURCES      = $(wildcard *.c) $(wildcard memory/$(MM).c) $(wildcard process/*.c) $(wildcard ipc/*.c)
SOURCES_ASM  = $(wildcard asm/*.asm)

OBJECTS      = $(SOURCES:.c=.o)
OBJECTS_ASM  = $(SOURCES_ASM:.asm=.o)

LOADERSRC    = loader.asm
LOADEROBJECT = $(LOADERSRC:.asm=.o)

all: $(KERNEL)

$(KERNEL): $(LOADEROBJECT) $(OBJECTS) $(OBJECTS_ASM)
	$(LD) $(LDFLAGS) --oformat=elf64-x86-64 -T kernel.ld -o kernel.elf $(LOADEROBJECT) $(OBJECTS) $(OBJECTS_ASM)
	$(OBJCOPY) -O binary kernel.elf $(KERNEL)

%.o: %.c
	$(GCC) $(GCCFLAGS) -MMD -MP -I./include -c $< -o $@

-include $(OBJECTS:.o=.d)

%.o: %.asm
	$(ASM) $(ASMFLAGS) $< -o $@

clean:
	find . -name '*.o' -delete
	find . -name '*.d' -delete
	rm -f $(KERNEL) kernel.elf

.PHONY: all clean