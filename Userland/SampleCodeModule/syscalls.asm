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
GLOBAL sys_create_process
GLOBAL sys_exit
GLOBAL sys_getpid
GLOBAL sys_kill
GLOBAL sys_block
GLOBAL sys_unblock
GLOBAL sys_nice
GLOBAL sys_yield
GLOBAL sys_waitpid
GLOBAL sys_wait_children
GLOBAL sys_ps
GLOBAL sys_reap_child
GLOBAL sys_sem_open
GLOBAL sys_sem_wait
GLOBAL sys_sem_post
GLOBAL sys_sem_close
GLOBAL sys_pipe
GLOBAL sys_close
GLOBAL sys_pipe_open
GLOBAL sys_kill_tree
GLOBAL sys_sem_wait_protected
GLOBAL sys_sem_post_protected
GLOBAL sys_sem_info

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

sys_create_process:
    mov rax, 10
    int 80h
    ret

sys_exit:
    mov rax, 11
    int 80h
    ret

sys_getpid:
    mov rax, 12
    int 80h
    ret

sys_kill:
    mov rax, 13
    int 80h
    ret

sys_block:
    mov rax, 14
    int 80h
    ret

sys_unblock:
    mov rax, 15
    int 80h
    ret

sys_nice:
    mov rax, 16
    int 80h
    ret

sys_yield:
    mov rax, 17
    int 80h
    ret

sys_waitpid:
    mov rax, 18
    int 80h
    ret

sys_wait_children:
    mov rax, 19
    int 80h
    ret

sys_ps:
    mov rax, 20
    int 80h
    ret

sys_reap_child:
    mov rax, 21
    int 80h
    ret

sys_sem_open:
    mov rax, 22
    int 80h
    ret

sys_sem_wait:
    mov rax, 23
    int 80h
    ret

sys_sem_post:
    mov rax, 24
    int 80h
    ret

sys_sem_close:
    mov rax, 25
    int 80h
    ret

sys_pipe:
    mov rax, 26
    int 80h
    ret

sys_close:
    mov rax, 27
    int 80h
    ret

sys_pipe_open:
    mov rax, 28
    int 80h
    ret

sys_kill_tree:
    mov rax, 29
    int 80h
    ret

sys_sem_wait_protected:
    mov rax, 30
    int 80h
    ret     

sys_sem_post_protected:     
    mov rax, 31
    int 80h
    ret

sys_sem_info:
    mov rax, 32
    int 80h
    ret