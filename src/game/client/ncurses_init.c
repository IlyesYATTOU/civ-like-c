#include <ncurses.h>
#include "ncurses_init.h"
#include "render.h"

void init_ncurses() {
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);

    if (has_colors()) {
        start_color();
        use_default_colors();

        init_pair(COLOR_PAIR_PLAINE, COLOR_GREEN, -1);
        init_pair(COLOR_PAIR_FORET, COLOR_GREEN, -1);
        init_pair(COLOR_PAIR_MONTAGNE, COLOR_YELLOW, -1);
        init_pair(COLOR_PAIR_EAU, COLOR_CYAN, -1);
        init_pair(COLOR_PAIR_DESERT, COLOR_RED, -1);
        init_pair(COLOR_PAIR_TOUNDRA, COLOR_BLUE, -1);
        init_pair(COLOR_PAIR_CURSOR, COLOR_RED, -1);
    }
}

void end_ncurses() {
    endwin();
}