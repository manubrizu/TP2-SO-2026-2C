GLOBAL _cli
GLOBAL _sti
GLOBAL picMasterMask
GLOBAL picSlaveMask
GLOBAL haltcpu
GLOBAL _hlt

GLOBAL _irq00Handler
GLOBAL _irq01Handler

GLOBAL _exception0Handler
GLOBAL _exception6Handler

GLOBAL _syscallHandler

GLOBAL _yieldHandler

GLOBAL _forceSwitch

EXTERN irqDispatcher

EXTERN exceptionDispatcher
EXTERN exceptionRegs

EXTERN syscallDispatcher

EXTERN schedule

EXTERN keyboardHandlePendingKill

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

    ;mov qword [rsp + 15*8], 0x400000

    popState
    iretq
%endmacro

%macro saveRegistersInto 1
    mov [%1 + 8*0], rax
    mov [%1 + 8*1], rbx
    mov [%1 + 8*2], rcx
    mov [%1 + 8*3], rdx

    mov [%1 + 8*4], rsi
    mov [%1 + 8*5], rdi
    mov [%1 + 8*6], rbp

    mov rax, [rsp + 8*3]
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
	;irqHandlerMaster 0
    pushState

    mov rdi, 0
    call irqDispatcher

    mov rdi, rsp
    call schedule  ;scheduler decide prox proceso
    mov rsp, rax

    mov al, 20h    ;EOI
    out 20h, al

    popState
    iretq

; INT 81h: cambio de contexto voluntario, sin timer ni EOI
_yieldHandler:
    pushState

    mov rdi, rsp
    call schedule
    mov rsp, rax

    popState
    iretq

_forceSwitch:
    int 81h
    ret

; Keyboard
_irq01Handler:
	;irqHandlerMaster 1
    pushState

    mov rdi, 1
    call irqDispatcher

    mov al, 20h
    out 20h, al

    call keyboardHandlePendingKill

    popState
    iretq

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