#include <ncurses.h>
#include "input.h"
#include "../map.h"
#include "camera.h"


int handle_input(int ch, int *cursor_x, int *cursor_y) {
    switch (ch) {
        case KEY_LEFT:
            if (*cursor_x > 0) (*cursor_x)--;
            break;
        case KEY_RIGHT:
            if (*cursor_x < Largeur - 1) (*cursor_x)++;
            break;
        case KEY_UP:
            if (*cursor_y > 0) (*cursor_y)--;
            break;
        case KEY_DOWN:
            if (*cursor_y < Hauteur - 1) (*cursor_y)++;
            break;
        case 'q':
        case 'Q':
            return 1;
    }

    camera_follow_cursor(*cursor_x, *cursor_y);
    return 0;
}