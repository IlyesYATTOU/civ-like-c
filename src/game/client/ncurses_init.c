#include <ncurses.h>
#include "ncurses_init.h"
#include "render.h"

void init_ncurses() { // Initialisation de ncurses et des couleurs
    initscr(); // Initialise le mode ncurses
    noecho(); // Empêche l'affichage des caractères tapés 
    curs_set(FALSE); // Cache le curseur du terminal
    keypad(stdscr, TRUE); // Active la lecture des touches spéciales (flèches, etc.)

    if (has_colors()) { // Vérifie si le terminal supporte les couleurs
        start_color(); // Active le mode couleur
        use_default_colors(); // Permet d'utiliser les couleurs par défaut du terminal (utile pour le fond transparent)

    init_pair(COLOR_PAIR_PLAINE,   COLOR_GREEN,   COLOR_BLACK); // Définit les paires de couleurs pour chaque type de terrain et le curseur
    init_pair(COLOR_PAIR_FORET,    COLOR_GREEN,   COLOR_BLACK);
    init_pair(COLOR_PAIR_MONTAGNE, COLOR_MAGENTA,   COLOR_BLACK);
    init_pair(COLOR_PAIR_EAU,      COLOR_BLUE,    COLOR_BLACK);
    init_pair(COLOR_PAIR_DESERT,   COLOR_RED,  COLOR_BLACK);
    init_pair(COLOR_PAIR_TOUNDRA,  COLOR_YELLOW,    COLOR_BLACK);
    init_pair(COLOR_PAIR_CURSOR,   COLOR_RED,     COLOR_BLACK);

    }
    else {
        endwin(); // Termine le mode ncurses avant d'afficher le message d'erreur
        fprintf(stderr, "Votre terminal ne supporte pas les couleurs.\n"); // Affiche un message d'erreur si les couleurs ne sont pas supportées
        exit(1); // Quitte le programme avec un code d'erreur
    }
}

void end_ncurses() {// Termine le mode ncurses
    endwin();
}