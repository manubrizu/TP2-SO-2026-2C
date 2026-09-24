GLOBAL _cli
GLOBAL _sti
GLOBAL picMasterMask
GLOBAL picSlaveMask
GLOBAL haltcpu
GLOBAL _hlt

GLOBAL _irq00Handler
GLOBAL _irq01Handler
GLOBAL _irq02Handler
GLOBAL _irq03Handler
GLOBAL _irq04Handler
GLOBAL _irq05Handler

GLOBAL _exception0Handler
GLOBAL _exception6Handler

GLOBAL _syscallHandler

EXTERN irqDispatcher

EXTERN exceptionDispatcher
EXTERN exceptionRegs
EXTERN keyboardCandidateRegs

EXTERN syscallDispatcher

SECTION .text

%macro pushState 0
	push rax
	push rbx
	push rcx
	push rdx
	push rbp
	push rdi
	push rsi
	push r8
	push r9
	push r10
	push r11
	push r12
	push r13
	push r14
	push r15
%endmacro

%macro popState 0
	pop r15
	pop r14
	pop r13
	pop r12
	pop r11
	pop r10
	pop r9
	pop r8
	pop rsi
	pop rdi
	pop rbp
	pop rdx
	pop rcx
	pop rbx
	pop rax
%endmacro

%macro saveKeyboardCandidateFromStack 0
    ; pushState dejó los registros originales en el stack.
    ; En este punto podemos usar RAX como auxiliar porque al final popState lo restaura.

    mov rax, [rsp + 14*8]
    mov [keyboardCandidateRegs + 8*0], rax       ; RAX

    mov rax, [rsp + 13*8]
    mov [keyboardCandidateRegs + 8*1], rax       ; RBX

    mov rax, [rsp + 12*8]
    mov [keyboardCandidateRegs + 8*2], rax       ; RCX

    mov rax, [rsp + 11*8]
    mov [keyboardCandidateRegs + 8*3], rax       ; RDX

    mov rax, [rsp + 8*8]
    mov [keyboardCandidateRegs + 8*4], rax       ; RSI

    mov rax, [rsp + 9*8]
    mov [keyboardCandidateRegs + 8*5], rax       ; RDI

    mov rax, [rsp + 10*8]
    mov [keyboardCandidateRegs + 8*6], rax       ; RBP

    lea rax, [rsp + 18*8]
    mov [keyboardCandidateRegs + 8*7], rax       ; RSP anterior a la IRQ

    mov rax, [rsp + 7*8]
    mov [keyboardCandidateRegs + 8*8], rax       ; R8

    mov rax, [rsp + 6*8]
    mov [keyboardCandidateRegs + 8*9], rax       ; R9

    mov rax, [rsp + 5*8]
    mov [keyboardCandidateRegs + 8*10], rax      ; R10

    mov rax, [rsp + 4*8]
    mov [keyboardCandidateRegs + 8*11], rax      ; R11

    mov rax, [rsp + 3*8]
    mov [keyboardCandidateRegs + 8*12], rax      ; R12

    mov rax, [rsp + 2*8]
    mov [keyboardCandidateRegs + 8*13], rax      ; R13

    mov rax, [rsp + 1*8]
    mov [keyboardCandidateRegs + 8*14], rax      ; R14

    mov rax, [rsp]
    mov [keyboardCandidateRegs + 8*15], rax      ; R15

    mov rax, [rsp + 15*8]
    mov [keyboardCandidateRegs + 8*16], rax      ; RIP

    mov rax, [rsp + 16*8]
    mov [keyboardCandidateRegs + 8*17], rax      ; CS

    mov rax, [rsp + 17*8]
    mov [keyboardCandidateRegs + 8*18], rax      ; RFLAGS
%endmacro

%macro irqHandlerMaster 1
	pushState

	mov rdi, %1 ; pasaje de parametro
	call irqDispatcher

	; signal pic EOI (End of Interrupt)
	mov al, 20h
	out 20h, al

	popState
	iretq
%endmacro

%macro exceptionHandler 1
    saveRegistersInto exceptionRegs

    pushState

    mov rdi, %1 ; pasaje de parametro
	call exceptionDispatcher

    mov qword [rsp + 15*8], 0x400000

    popState
    iretq
%endmacro

%macro saveExceptionRegisters 0
    mov [exceptionRegs + 8*0], rax
    mov [exceptionRegs + 8*1], rbx
    mov [exceptionRegs + 8*2], rcx
    mov [exceptionRegs + 8*3], rdx

    mov [exceptionRegs + 8*4], rsi
    mov [exceptionRegs + 8*5], rdi
    mov [exceptionRegs + 8*6], rbp

    lea rax, [rsp + 8*3]
    mov [exceptionRegs + 8*7], rax      

    mov [exceptionRegs + 8*8], r8
    mov [exceptionRegs + 8*9], r9
    mov [exceptionRegs + 8*10], r10
    mov [exceptionRegs + 8*11], r11
    mov [exceptionRegs + 8*12], r12
    mov [exceptionRegs + 8*13], r13
    mov [exceptionRegs + 8*14], r14
    mov [exceptionRegs + 8*15], r15

    mov rax, [rsp]                       
    mov [exceptionRegs + 8*16], rax

    mov rax, [rsp + 8]                   ; CS
    mov [exceptionRegs + 8*17], rax

    mov rax, [rsp + 8*2]                 ; RFLAGS
    mov [exceptionRegs + 8*18], rax
%endmacro

%macro saveRegistersInto 1
    mov [%1 + 8*0], rax
    mov [%1 + 8*1], rbx
    mov [%1 + 8*2], rcx
    mov [%1 + 8*3], rdx

    mov [%1 + 8*4], rsi
    mov [%1 + 8*5], rdi
    mov [%1 + 8*6], rbp

    lea rax, [rsp + 8*3]
    mov [%1 + 8*7], rax         ; RSP anterior

    mov [%1 + 8*8], r8
    mov [%1 + 8*9], r9
    mov [%1 + 8*10], r10
    mov [%1 + 8*11], r11
    mov [%1 + 8*12], r12
    mov [%1 + 8*13], r13
    mov [%1 + 8*14], r14
    mov [%1 + 8*15], r15

    mov rax, [rsp]              ; RIP
    mov [%1 + 8*16], rax

    mov rax, [rsp + 8]          ; CS
    mov [%1 + 8*17], rax

    mov rax, [rsp + 8*2]        ; RFLAGS
    mov [%1 + 8*18], rax
%endmacro

_hlt:
	sti
	hlt
	ret

_cli:
	cli
	ret


_sti:
	sti
	ret

picMasterMask:
	push rbp
    mov rbp, rsp
    mov ax, di
    out	21h,al
    pop rbp
    retn

picSlaveMask:
	push    rbp
    mov     rbp, rsp
    mov     ax, di  ; ax = mascara de 16 bits
    out	0A1h,al
    pop     rbp
    retn


;8254 Timer (Timer Tick)
_irq00Handler:
	irqHandlerMaster 0

; Keyboard
_irq01Handler:
    pushState

    saveKeyboardCandidateFromStack

    mov rdi, 1
    call irqDispatcher

    mov al, 20h
    out 20h, al

    popState
    iretq

;Cascade pic never called
_irq02Handler:
	irqHandlerMaster 2

;Serial Port 2 and 4
_irq03Handler:
	irqHandlerMaster 3

;Serial Port 1 and 3
_irq04Handler:
	irqHandlerMaster 4

;USB
_irq05Handler:
	irqHandlerMaster 5


;Zero Division Exception
_exception0Handler:
	exceptionHandler 0

;Invalid Opcode Exception
_exception6Handler:
	exceptionHandler 6

haltcpu:
	cli
	hlt
	ret

; ---------------------------------------------------
; INT 80h - Syscalls Userland -> Kernel
; ---------------------------------------------------
_syscallHandler:
    push rbx
    push rcx
    push rdx
    push rbp
    push rdi
    push rsi
    push r8
    push r9
    push r10
    push r11
    push r12
    push r13
    push r14
    push r15

    mov r9, rax

    call syscallDispatcher

    pop r15
    pop r14
    pop r13
    pop r12
    pop r11
    pop r10
    pop r9
    pop r8
    pop rsi
    pop rdi
    pop rbp
    pop rdx
    pop rcx
    pop rbx

    iretq


SECTION .bss
	aux resq 1