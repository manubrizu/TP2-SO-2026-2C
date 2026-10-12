GLOBAL cpuVendor
GLOBAL inb
GLOBAL outb
GLOBAL _xchg

section .text

inb:			; inportb  lee 1 byte desde un puerto de hardware.
    mov dx, di
    in al, dx
    ret

outb: 			; outporb escribe 1 byte en un puerto de hardware.
	mov dx, di
    mov al, sil
    out dx, al
    ret

cpuVendor:
	push rbp
	mov rbp, rsp

	push rbx

	mov rax, 0
	cpuid


	mov [rdi], ebx
	mov [rdi + 4], edx
	mov [rdi + 8], ecx

	mov byte [rdi+13], 0

	mov rax, rdi

	pop rbx

	mov rsp, rbp
	pop rbp
	ret

_xchg: 			; cambia el valor de una variable y devuelve el valor que tenía antes de forma atómica
    mov eax, esi
    xchg eax, [rdi]
    ret