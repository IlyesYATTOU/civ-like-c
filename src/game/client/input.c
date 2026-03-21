#include <ncurses.h>
#include "input.h"

int handle_input(int *x, int *y) {
    int ch = getch();

    switch (ch) {
        case KEY_UP:    (*y)--; break;
        case KEY_DOWN:  (*y)++; break;
        case KEY_LEFT:  (*x)--; break;
        case KEY_RIGHT: (*x)++; break;
        case 'q': return 1;
    }

    return 0;
}