section .text

GLOBAL sys_read
GLOBAL sys_write
GLOBAL sys_clear_screen
GLOBAL sys_backspace
GLOBAL sys_set_cursor_position
GLOBAL sys_set_cursor_enabled
GLOBAL sys_get_msec
GLOBAL sys_malloc
GLOBAL sys_free
GLOBAL sys_mem_status

sys_read:
    mov rax, 0
    int 80h
    ret

sys_write:
    mov rax, 1
    int 80h
    ret

sys_clear_screen:
    mov rax, 2
    int 80h
    ret

sys_backspace:
    mov rax, 3
    int 80h
    ret

sys_set_cursor_position:
    mov rax, 4
    int 80h
    ret

sys_set_cursor_enabled:
    mov rax, 5
    int 80h
    ret

sys_get_msec:
    mov rax, 6
    int 80h
    ret

sys_malloc:
    mov rax, 7
    int 80h
    ret

sys_free:
    mov rax, 8
    int 80h
    ret

sys_mem_status:
    mov rax, 9
    int 80h
    ret