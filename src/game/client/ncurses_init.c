#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include "ncurses_init.h"
#include "render.h"

void init_ncurses() {
    initscr();
<<<<<<< HEAD
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
=======
    cbreak();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    leaveok(stdscr, TRUE);   // Empêche le terminal de déplacer le curseur matériel, évite le scrolling
    scrollok(stdscr, FALSE); // Désactive formellement le scroll du terminal
    set_escdelay(25);
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081

    // Souris
    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);
    mouseinterval(0);

    if (has_colors()) {
        start_color();
        use_default_colors();

        init_pair(COLOR_PAIR_PLAINE,   COLOR_GREEN,   COLOR_BLACK);
        init_pair(COLOR_PAIR_FORET,    COLOR_GREEN,   COLOR_BLACK);
        init_pair(COLOR_PAIR_MONTAGNE, COLOR_MAGENTA, COLOR_BLACK);
        init_pair(COLOR_PAIR_EAU,      COLOR_BLUE,    COLOR_BLACK);
        init_pair(COLOR_PAIR_DESERT,   COLOR_YELLOW,     COLOR_BLACK);
        init_pair(COLOR_PAIR_TOUNDRA,  COLOR_CYAN,    COLOR_BLACK);
        init_pair(COLOR_PAIR_CURSOR,   COLOR_RED,     COLOR_BLACK);
<<<<<<< HEAD
=======
        //Couleur gold
        init_pair(8, COLOR_YELLOW,   COLOR_BLACK); // Couleur pour les unités (modifiable)
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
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