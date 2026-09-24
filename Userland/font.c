#include <font.h>

static int currentScale = 2;

void setFontPlus() {
    if (currentScale < 5) {
        currentScale++;
        sys_set_font_size(currentScale); 
        printf("Font size increased \n");
    } else {
        printf("Error: Maximum font scale reached (5).\n");
    }
}

void setFontMinus() {
    if (currentScale > 1) {
        currentScale--;
        sys_set_font_size(currentScale); 
        printf("Font size decreased\n");
    } else {
        printf("Error: Minimum font scale reached (1).\n");
    }
}