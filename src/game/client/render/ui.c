#include <ncurses.h>
#include "../render.h"
<<<<<<< HEAD
#include <string.h>

=======
#include <string.h>                                                                                                                 
#include "../../technologies.h"
#include "../../game.h"
#include "../gamestate.h"
#include "../../deplacement.h"
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081

WINDOW *top_ui = NULL; // Fenêtre pour la zone de l'interface utilisateur en haut de l'écran NULL indique que la fenêtre n'est pas encore créée.
WINDOW *right_ui = NULL;
WINDOW *bottom_ui = NULL;
WINDOW *map_win = NULL;
WINDOW *unit_win = NULL;
<<<<<<< HEAD
=======
WINDOW *tech_tree = NULL;
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081

void InitUI() { // Initialise les fenêtres pour l'interface utilisateur. Si les fenêtres existent déjà, elles sont détruites avant d'être recréées avec les nouvelles dimensions calculées dans ComputeLayout().
    if (top_ui) delwin(top_ui); // delwin detruit une fenetre et free 
    if (right_ui) delwin(right_ui);
    if (bottom_ui) delwin(bottom_ui);
    if (map_win) delwin(map_win);
    if (unit_win) delwin(unit_win);
<<<<<<< HEAD
=======
    if (tech_tree) delwin(tech_tree);
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081

    top_ui = newwin(UI_HEIGHT, COLS, 0, 0); // newwin cree une fenetre avec comme parametres la hauteur, la largeur, la position y et la position x de la fenetre

    right_ui = newwin( 
        LINES - UI_HEIGHT - UI_BOTTOM_HEIGHT,
        COLS - MAP_WIDTH,
        UI_HEIGHT,
        MAP_WIDTH
    );

    bottom_ui = newwin(UI_BOTTOM_HEIGHT, COLS, LINES - UI_BOTTOM_HEIGHT, 0);

    map_win = newwin(MAP_HEIGHT, MAP_WIDTH, UI_HEIGHT, 0);

    unit_win = newwin(10, 15, 0, 0); //Initalise 
<<<<<<< HEAD
=======

    int TechHeight = 0.75*LINES;
    int TechWidth = COLS;
    int TechDebY = (LINES - TechHeight) / 2;
    int TechDebX = (COLS - TechWidth) / 2;
    tech_tree = newwin(TechHeight, TechWidth, TechDebY, TechDebX); // Initialise la fenêtre de l'arbre technologique
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
}

void DrawBackground() { // Efface la zone de la carte en dessinant des espaces.
    werase(map_win); // werase efface le contenu de la fenêtre spécifiée en remplissant la zone avec des espaces et en réinitialisant les attributs de tous les caractères à leurs valeurs par défaut.
<<<<<<< HEAD
    wrefresh(map_win); // wrefresh met à jour la fenêtre spécifiée en affichant les modifications apportées depuis le dernier rafraîchissement. Cela rend les changements visibles à l'écran.
}

void DrawTopUi() { // Dessine une interface utilisateur en haut de l'écran. Affiche des informations sur le jeu, le tour actuel, etc.
    werase(top_ui); //nettoie la zone
    wattron(top_ui, A_DIM); //attron pour les windows

    box(top_ui, 0, 0); // Dessine une bordure autour de la fenêtre spécifiée en utilisant les caractères de bordure par défaut. Les paramètres 0, 0 indiquent que les caractères de bordure par défaut doivent être utilisés pour les coins et les côtés.

    wattroff(top_ui, A_DIM);
    wrefresh(top_ui);
}
=======
}

void DrawTopUi(Game* game) { // Dessine une interface utilisateur en haut de l'écran. Affiche des informations sur le jeu, le tour actuel, etc.
    werase(top_ui);
    box(top_ui, 0, 0);

    int x = COLS/2 - 20;
    int y = 1;

    mvwprintw(top_ui, y, x, "Tour: %d | ", game->tour);
    
    wattron(top_ui, COLOR_PAIR(COLOR_BLUE));
    mvwprintw(top_ui, y, x + 9, "Science: %d | ", game->science_totale);
    wattroff(top_ui, COLOR_PAIR(COLOR_BLUE));

    
    wattron(top_ui, COLOR_PAIR(COLOR_PAIR_DESERT)); // Utilise la couleur définie pour les unités (modifiable)
    mvwprintw(top_ui, y, x + 9 + 12, "Or: %d", game->or_total);
    wattroff(top_ui, COLOR_PAIR(COLOR_PAIR_DESERT));
    
}   
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081

void DrawRightUi() { // Dessine une interface utilisateur à droite de l'écran. Affiche des informations sur les unités, les ressources, etc.
    werase(right_ui);
    wattron(right_ui, A_DIM);

    box(right_ui, 0, 0);

    wattroff(right_ui, A_DIM);
<<<<<<< HEAD
    wrefresh(right_ui);
=======
    
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
}

void DrawBottomUi() {
    werase(bottom_ui);
<<<<<<< HEAD
    wattron(bottom_ui, A_DIM);

    box(bottom_ui, 0, 0);

    wattron(bottom_ui, A_BOLD);

    const char *text = "Entrer : Selectionner | Flèches : Déplacer le curseur | +/- : Zoom | Q : Quitter";
    int x = (getmaxx(bottom_ui) - strlen(text)) / 2; // Calcule la position x pour centrer le texte dans la fenêtre en soustrayant la longueur du texte de la largeur de la fenêtre et en divisant par 2.

    mvwprintw(bottom_ui, 1, x, "%s", text); // mvwprintw imprime une chaîne formatée dans la fenêtre spécifiée à la position (y, x) donnée. Ici, le texte est imprimé à la ligne 1 (deuxième ligne) et à la position x calculée pour le centrer.

    wattroff(bottom_ui, A_BOLD);
    wattroff(bottom_ui, A_DIM);

    wrefresh(bottom_ui);
}

void DrawUnitUI(int x, int y) { // Dessine une interface utilisateur spécifique pour une unité à la position (x, y) sur la carte. Affiche des informations sur l'unité, ses points de vie, etc.
    if (!DetailUnit) { // Si le niveau de détail est à 0, ne rien afficher.
        return; 
    }
=======
    box(bottom_ui, 0, 0);
    if (currentState == STATE_MAP) {
        mvwprintw(bottom_ui, 1, COLS/2 - strlen("Utilisez les fleches pour deplacer le curseur. T pour l'arbre technologique. +/- pour zoomer/dezoomer.")/2, "Utilisez les fleches pour deplacer le curseur. T pour l'arbre technologique. +/- pour zoomer/dezoomer.");
    }
    else if (currentState == STATE_UNIT_MENU) {
        mvwprintw(bottom_ui, 1, COLS/2 - strlen("Enter : Selectionner / Valider | Echap : Annuler | ↓↕ : Choisir")/2, "Enter : Selectionner / Valider | Echap : Annuler | ↓↕ : Choisir");
    }
    
}

void DrawUnitUI(int x, int y, Map* map) {

    if (currentState != STATE_UNIT_MENU)
        return;

    if (map->cases[y][x].unit == NULL)
        return;

    Unit* u = map->cases[y][x].unit;
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081

    int screen_x = HexaEcranX(x, y);
    int screen_y = HexaEcranY(y);

<<<<<<< HEAD
    int box_w = 15;
    int box_h = 10;

    int render_x = (screen_x + box_w > MAP_WIDTH) ? screen_x - box_w : screen_x + 1; // Si le rendu à droite du curseur dépasse la zone de la carte, on rend à gauche du curseur, sinon à droite. On ajoute 1 pour éviter de dessiner sur le curseur lui-même.
    int render_y = (screen_y - box_h < UI_HEIGHT) ? screen_y + 1 : screen_y - box_h; // Si le rendu au-dessus du curseur dépasse la zone de l'interface utilisateur en haut, on rend en dessous du curseur, sinon au-dessus. On ajoute 1 pour éviter de dessiner sur le curseur lui-même.
=======
    int box_w = 18;
    int box_h = 10;

    int render_x = (screen_x + box_w > MAP_WIDTH) ? screen_x - box_w : screen_x + 1;
    int render_y = (screen_y - box_h < UI_HEIGHT) ? screen_y + 1 : screen_y - box_h;
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081

    mvwin(unit_win, render_y, render_x);

    werase(unit_win);
    box(unit_win, 0, 0);

<<<<<<< HEAD
    mvwprintw(unit_win, 1, 1, "Unit");
    mvwprintw(unit_win, 2, 1, "X:%d Y:%d", x, y);

    wrefresh(unit_win);
}
=======
    mvwprintw(unit_win, 1, box_w/2 - strlen(u->name)/2, "%s", u->name);

    int max_hp = UNIT_DATA_DICT[u->type].max_hp;
    int hp = u->hp;

    mvwprintw(unit_win, 2, 1, "HP: %d/%d", hp, max_hp);

    int bar_width = box_w - 2;
    int filled = (hp * bar_width) / max_hp;

    for (int i = 0; i < bar_width; i++) {
        if (i < filled -1) {
            wattron(unit_win, COLOR_PAIR(COLOR_GREEN));
            mvwprintw(unit_win, 3, i + 1, "█");
            wattroff(unit_win, COLOR_PAIR(COLOR_GREEN));
        } else {
            wattron(unit_win, A_DIM);
            mvwprintw(unit_win, 3, i + 1, "░");
            wattroff(unit_win, A_DIM);
        }
    }

    mvwprintw(unit_win, 4, 1, "Att: %d Def: %d", u->attack, u->defense);
    mvwprintw(unit_win, 5, 1, "MP : %d", u->move_points);

    int menu_y = box_h - 3;

    if (UnitMenuSelection == 0) wattron(unit_win, A_REVERSE);
    mvwprintw(unit_win, menu_y, 1, "Se deplacer");
    wattroff(unit_win, A_REVERSE);

    if (UnitMenuSelection == 1) wattron(unit_win, A_REVERSE);
    mvwprintw(unit_win, menu_y + 1, 1, "Attaquer");
    wattroff(unit_win, A_REVERSE);

    
}

void DrawMoveOverlay(int x, int y, int xvoulu, int yvoulu, Map* map) {
    if (currentState != STATE_MOVE)
        return;
    Unit* u = map->cases[y][x].unit;
    if (u == NULL) return;
    Noeux* path = AStar(map, x, y, xvoulu, yvoulu, u->move_points);
    if (path == NULL) return;
    Point resultpath[Hauteur*Largeur];
    int len = ReturnChemin(path, resultpath);
    for (int i = 0; i < len; i++) {
        int x = resultpath[i].x;
        int y = resultpath[i].y;
        wattron(map_win, COLOR_PAIR(COLOR_PAIR_CURSOR));
        mvwaddch(map_win, HexaEcranY(y) + HEX_H/2, HexaEcranX(x,y) + HEX_W/2, '-');
        wattron(map_win, COLOR_PAIR(COLOR_PAIR_CURSOR));
    }
}

void DrawTechLink(WINDOW *win, TechNode *parent, int cameraxTech, int camerayTech) {
    int x1 = 2 + parent->depth * 28 + strlen(parent->tech->name);
    int y1 = parent->posY;

    x1 -= cameraxTech;
    y1 -= camerayTech;
    for (List *s = parent->tech->sons; s != NULL; s = s->next) {
        TechNode *child = FindNode(s->tech);

        int x2 = 2 + child->depth * 28;
        int y2 = child->posY;

        x2 -= cameraxTech;
        y2 -= camerayTech;
        // ligne horizontale
        for (int x = x1 + 1; x < x2; x++) {
            mvwaddch(win, y1, x, ACS_HLINE);
        }

        // ligne verticale si nécessaire
        if (y1 != y2) {
            int minY = y1 < y2 ? y1 : y2; //si else classique mais compact ducoup 
            int maxY = y1 < y2 ? y2 : y1;

            for (int y = minY; y <= maxY; y++) {
                mvwaddch(win, y, x2 - 1, ACS_VLINE); //ligne verticale à une position fixe avant le nom de la technologie enfant
            }
        }
    }
}

void DrawTechTree(int cameraxTech, int camerayTech) {
    
    werase(tech_tree);
    box(tech_tree, 0, 0);
    for (int i = 0; i < NodeCount; i++) {
        DrawTechLink(tech_tree, &nodes[i], cameraxTech, camerayTech);
    }
    
    for (int i = 0; i < NodeCount; i++) {
        TechNode *node = &nodes[i];

        int reelx = 2 + node->depth * 28;
        int reely = node->posY;

        int x = reelx - cameraxTech;
        int y = reely - camerayTech;

        if (y > 0 && y < getmaxy(tech_tree) - 1 &&
            x > 0 && x < getmaxx(tech_tree) - 1) {
            mvwprintw(tech_tree, y, x, "%s", node->tech->name);
        }
    }
}
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
