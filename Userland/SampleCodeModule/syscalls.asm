section .text

GLOBAL sys_read
GLOBAL sys_write
GLOBAL sys_clear_screen
GLOBAL sys_draw_rect
GLOBAL sys_set_font_size
GLOBAL sys_get_time
GLOBAL sys_backspace
GLOBAL sys_get_regs
GLOBAL sys_draw_sprite
GLOBAL sys_set_cursor_position
GLOBAL sys_set_cursor_enabled
GLOBAL sys_draw_text
GLOBAL sys_play_sound
GLOBAL sys_stop_sound
GLOBAL sys_play_music
GLOBAL sys_delay_ms
GLOBAL sys_get_msec

GLOBAL sys_set_target_hash
GLOBAL sys_get_target_hash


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

sys_draw_rect:
    mov rax, 3
    int 80h
    ret

sys_set_font_size:
    mov rax, 4
    int 80h
    ret

sys_get_time:
    mov rax, 5
    int 80h
    ret

sys_get_regs:
    mov rax, 6
    int 80h
    ret

sys_backspace:
    mov rax, 7
    int 80h
    ret

sys_draw_sprite:
    mov rax, 8
    int 80h
    ret

sys_set_cursor_position:
    mov rax, 9
    int 80h
    ret

sys_set_cursor_enabled:
    mov rax, 10
    int 80h
    ret
    
sys_draw_text:
    mov rax, 11
    int 80h
    ret

sys_play_sound:
    mov rax, 12
    int 80h
    ret

sys_stop_sound:
    mov rax, 13
    int 80h
    ret 

sys_delay_ms:
    mov rax, 14
    int 80h
    ret

sys_get_msec:
    mov rax, 15
    int 80h
    ret

sys_play_music:
    mov rax, 16
    int 80h
    ret    

sys_set_target_hash:
    mov rax, 17
    int 80h
    ret

sys_get_target_hash:
    mov rax, 18
    int 80h
    ret
