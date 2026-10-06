set confirm off
set architecture i386:x86-64
set disassembly-flavor intel
file Kernel/kernel.elf
target remote localhost:1234
add-symbol-file Userland/sampleCodeModule.elf 0x400000
hbreak kernel.c:main