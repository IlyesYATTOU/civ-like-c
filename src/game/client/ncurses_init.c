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

    init_pair(COLOR_PAIR_PLAINE,   COLOR_GREEN,   COLOR_BLACK);
    init_pair(COLOR_PAIR_FORET,    COLOR_GREEN,   COLOR_BLACK);
    init_pair(COLOR_PAIR_MONTAGNE, COLOR_MAGENTA,   COLOR_BLACK);
    init_pair(COLOR_PAIR_EAU,      COLOR_BLUE,    COLOR_BLACK);
    init_pair(COLOR_PAIR_DESERT,   COLOR_RED,  COLOR_BLACK);
    init_pair(COLOR_PAIR_TOUNDRA,  COLOR_YELLOW,    COLOR_BLACK);
    init_pair(COLOR_PAIR_CURSOR,   COLOR_RED,     COLOR_BLACK);

    }
    else {
        endwin();
        fprintf(stderr, "Votre terminal ne supporte pas les couleurs.\n");
        exit(1);
    }
}

void end_ncurses() {
    endwin();
}