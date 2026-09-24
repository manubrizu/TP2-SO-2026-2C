#include <syscallDispatcher.h>

typedef struct {
    const char * text;
    uint32_t x;
    uint32_t y;
    uint32_t color;
    uint32_t scale;
} Text ;

uint64_t syscallDispatcher(uint64_t fd, uint64_t buffer, uint64_t count, uint64_t arg4, uint64_t arg5, uint64_t sysID) {

    switch (sysID) {
        case SYS_READ: {
            char c = keyboardReadChar();

            if (c == 0) {
                return 0;  
            }

            if (count > 0) {
                ((char *)buffer)[0] = c;
                return 1;  
            }

            return 0;
        }

        case SYS_WRITE: {
            const char* str = (const char*)buffer;

            for (uint64_t i = 0; i < count; i++) {
                terminalPutChar(str[i]);
            }

            return count;
        }

        case SYS_CLEAR_SCREEN:
            terminalClear();
            return 0;

        case SYS_DRAW_RECT:
            drawRect(
                (uint32_t) fd,      
                (uint32_t) buffer,  
                (uint32_t) count,   
                (uint32_t) arg4,   
                (uint32_t) arg5     
            );
            return 0;

        case SYS_SET_FONT_SIZE:
            terminalSetScale((uint64_t) fd);
            return 0;    

        case SYS_GET_TIME:
            getTime((RTC*) fd);
            return 0;
        
        case SYS_GET_REGS:
            return getSavedRegisters((REGS *) fd);         

        case SYS_BACKSPACE:
            terminalBackspace();
            return 0;

        typedef struct {
            uint32_t x, y;
            const uint8_t  *sprite;
            uint32_t w, h;
            const uint32_t *palette;
        } SpriteArgs;
        
        case SYS_DRAW_SPRITE: {
            const SpriteArgs *a = (const SpriteArgs *)fd;
            drawSprite(a->x, a->y, a->sprite, a->w, a->h, a->palette);
            return 0;
        }

        case SYS_SET_CURSOR_POSITION:
            terminalSetCursorPosition(fd, buffer);
            return 0;
        
        case SYS_SET_CURSOR_ENABLED:
            terminalSetCursorEnabled(fd);
            return 0;
        
        case SYS_DRAW_TEXT: 
            const Text * args = (const Text *) fd;
            drawTextScaled(args->text, args->x, args->y, args->color, args->scale);
            return 0;
    
        case SYS_SET_TARGET_HASH:
            setTargetHash((uint64_t) fd);
            return 0;

        case SYS_GET_TARGET_HASH:
            return getTargetHash();  

        case SYS_PLAY_SOUND:
            beep((uint32_t) fd, buffer);
            return 0;
            
        case SYS_STOP_SOUND:
            nosound();
            return 0; 

        case SYS_PLAY_MUSIC:
            play_sound((uint32_t) fd);   
            return 0;
            
        case SYS_DELAY_MS:
            delay_ms((uint64_t) fd); 
            return 0;   

        case SYS_GET_MSEC:
            return msec_elapsed();  
         
        default:
            return 0;
    }
}