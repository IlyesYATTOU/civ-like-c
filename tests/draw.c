#include <ncurses.h>

void draw_hex(int sx, int sy, char glyph, int map_y) {
    if (map_y == 0) {
        mvaddch(sy, sx + 1, '_');
        mvaddch(sy, sx + 2, '_');
    }

    mvaddch(sy + 1, sx, '/');
    mvaddch(sy + 1, sx + 3, '\\');
    
    // middle characters
    mvaddch(sy + 1, sx + 1, glyph);
    mvaddch(sy + 1, sx + 2, ' ');

    mvaddch(sy + 2, sx, '\\');
    mvaddch(sy + 2, sx + 1, '_');
    mvaddch(sy + 2, sx + 2, '_');
    mvaddch(sy + 2, sx + 3, '/');
}

int main() {
    initscr();
    for (int y = 0; y < 10; y++) {
        for (int x = 0; x < 10; x++) {
            int sx = x * 6 + ((y % 2) ? 3 : 0);
            int sy = y * 1;
            draw_hex(sx, sy, '.', y);
        }
    }
    refresh();
    getch();
    endwin();
    return 0;
}
