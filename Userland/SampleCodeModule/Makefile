include ../Makefile.inc

MODULE=0000-sampleCodeModule.bin

SOURCES=$(wildcard ../*.c)
SOURCES_ASM=$(wildcard *.asm)
OBJECTS_ASM=$(SOURCES_ASM:.asm=.o)

all: $(MODULE)

%.o: %.asm
	$(ASM) $(ASMFLAGS) $< -o $@

$(MODULE): $(SOURCES) $(OBJECTS_ASM) _loader.c
	$(GCC) $(GCCFLAGS) -I../include -T sampleCodeModule.ld _loader.c $(SOURCES) $(OBJECTS_ASM) -o ../$(MODULE)

clean:
	rm -rf *.o ../$(MODULE)

.PHONY: all clean