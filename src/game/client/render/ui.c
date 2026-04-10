#include <ncurses.h>
#include "../render.h"
#include <string.h>


static void DrawBox(int start_y, int start_x, int height, int width) {
    for (int y = start_y; y < start_y + height; y++) {
        for (int x = start_x; x < start_x + width; x++) {
            if (y == start_y || y == start_y + height - 1) {
                mvaddch(y, x, '-');
            } else if (x == start_x || x == start_x + width - 1) {
                mvaddch(y, x, '|');
            } else {
                mvaddch(y, x, ' ');
            }
        }
    }
    mvaddch(start_y, start_x, '+');
    mvaddch(start_y, start_x + width - 1, '+');
    mvaddch(start_y + height - 1, start_x, '+');
    mvaddch(start_y + height - 1, start_x + width - 1, '+');
}

void draw_background() { // Dessine le fond de la carte en remplissant la zone de la carte avec des espaces.
    // Plus de couleur de fond verte
    for (int y = UI_HEIGHT; y < UI_HEIGHT + MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            mvaddch(y, x, ' ');
        }
    }
}

void DrawTopUi() { // Dessine une interface utilisateur en haut de l'écran. Affiche des informations sur le jeu, le tour actuel, etc.
    attron(A_DIM);

    for (int y = 0; y < UI_HEIGHT; y++) {
        for (int x = 0; x < COLS; x++) {
            mvaddch(y, x, ' ');
        }
    }

    for (int x = 0; x < COLS; x++) {
        mvaddch(UI_HEIGHT - 1, x, '=');
    }

    mvaddch(UI_HEIGHT - 1, 0, '+');
    mvaddch(UI_HEIGHT - 1, COLS - 1, '+');

    attroff(A_DIM);
}

void draw_right_ui() {  // Dessine une interface utilisateur à droite de l'écran. Affiche des informations sur les unités, les ressources, etc.
    attron(A_DIM);

    int start_x = MAP_WIDTH;

    for (int y = UI_HEIGHT; y < LINES - UI_BOTTOM_HEIGHT; y++) {
        for (int x = start_x; x < COLS; x++) {
            mvaddch(y, x, ' ');
        }
    }

    for (int y = UI_HEIGHT; y < LINES - UI_BOTTOM_HEIGHT; y++) {
        mvaddch(y, start_x, '|');
    }

    attroff(A_DIM);
}

void DrawBottomUi() {// Dessine une interface utilisateur en bas de l'écran. Affiche des informations sur les commandes disponibles, etc.
    attron(A_DIM);

    int start_y = LINES - UI_BOTTOM_HEIGHT;
    for (int y = start_y; y < LINES; y++) {
        for (int x = 0; x < COLS; x++) {
            mvaddch(y, x, ' ');
        }
    }

    for (int x = 0; x < COLS; x++) {
        mvaddch(start_y, x, '=');
    }

    mvaddch(start_y, 0, '+');
    mvaddch(start_y, COLS - 1, '+');
    
    attron(A_BOLD);
    int x = (COLS - strlen("Entrer : Selectionner | Flèches : Déplacer le curseur | +/- : Zoom | Q : Quitter"))/2;  
    int y = LINES - UI_BOTTOM_HEIGHT + 1;
    mvprintw(y,x, "Entrer : Selectionner | Flèches : Déplacer le curseur | +/- : Zoom | Q : Quitter");
    attroff(A_BOLD);

    attroff(A_DIM);
}

void DrawUnitUI(int x, int y) { // Dessine une interface utilisateur spécifique pour une unité à la position (x, y) sur la carte. Affiche des informations sur l'unité, ses points de vie, etc.
    if (DetailUnit == 0) {
        return; // Si le niveau de détail est à 0, ne rien afficher.
    }
    int screen_x = HexaEcranX(x, y);
    int screen_y = HexaEcranY(y);
    if (screen_x + 15 > MAP_WIDTH) { //depasse a droite => rendre a gauche du curseur
        if (screen_y - 10 < UI_HEIGHT) { // si on depasse en haut , on affiche en bas du curseur
            for (int i = 1; i < 11; i++) {
                for (int j = 1; j < 15; j++) {
                    mvaddch(screen_y + i, screen_x - j, ' ');
                }
            }
        } else { //sinon afficher a gauche/haut du curseur
        for (int i = 0; i < 10; i++) {
            for (int j = 1; j < 15; j++) {
                mvaddch(screen_y - i, screen_x - j, ' ');
            }
        }
    }
    }
    else { //sinon afficher a droite/haut du curseur
            if (screen_y - 10 < UI_HEIGHT) { // si on depasse en haut , on affiche en bas du curseur
                for (int i = 1; i < 11; i++) {
                    for (int j = 1; j < 15; j++) {
                        mvaddch(screen_y + i, screen_x + j, ' ');
                    }
                }
            } 
            else { //sinon afficher a droite/haut du curseur
                for (int i = 0; i < 10; i++) {
                    for (int j = 1; j < 15; j++) {
                        mvaddch(screen_y - i, screen_x + j + 1, ' ');
                    }
                }    
            }
    }
}


