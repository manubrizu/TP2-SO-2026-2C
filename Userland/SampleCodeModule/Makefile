include ../Makefile.inc

MODULE=0000-sampleCodeModule.bin

SOURCES=$(wildcard ../*.c) $(wildcard ../programs/*.c) $(wildcard ../tests/*.c) $(wildcard ../lib/*.c)
HEADERS=$(wildcard ../include/*.h) $(wildcard ../tests/*.h)
SOURCES_ASM=$(wildcard *.asm)
OBJECTS_ASM=$(SOURCES_ASM:.asm=.o)

all: $(MODULE)

%.o: %.asm
	$(ASM) $(ASMFLAGS) $< -o $@

$(MODULE): $(SOURCES) $(HEADERS) $(OBJECTS_ASM) _loader.c
	$(GCC) $(GCCFLAGS) -I../include -I../tests -T sampleCodeModule.ld _loader.c $(SOURCES) $(OBJECTS_ASM) -o ../$(MODULE)

clean:
	rm -rf *.o ../$(MODULE)

.PHONY: all clean