#include <ncurses.h>
#include "../render.h"
#include <string.h>
#include "../../technologies.h"

WINDOW *top_ui = NULL; // Fenêtre pour la zone de l'interface utilisateur en haut de l'écran NULL indique que la fenêtre n'est pas encore créée.
WINDOW *right_ui = NULL;
WINDOW *bottom_ui = NULL;
WINDOW *map_win = NULL;
WINDOW *unit_win = NULL;
WINDOW *tech_tree = NULL;

void InitUI() { // Initialise les fenêtres pour l'interface utilisateur. Si les fenêtres existent déjà, elles sont détruites avant d'être recréées avec les nouvelles dimensions calculées dans ComputeLayout().
    if (top_ui) delwin(top_ui); // delwin detruit une fenetre et free 
    if (right_ui) delwin(right_ui);
    if (bottom_ui) delwin(bottom_ui);
    if (map_win) delwin(map_win);
    if (unit_win) delwin(unit_win);
    if (tech_tree) delwin(tech_tree);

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

    int TechHeight = 0.75*LINES;
    int TechWidth = COLS;
    int TechDebY = (LINES - TechHeight) / 2;
    int TechDebX = (COLS - TechWidth) / 2;
    tech_tree = newwin(TechHeight, TechWidth, TechDebY, TechDebX); // Initialise la fenêtre de l'arbre technologique
}

void DrawBackground() { // Efface la zone de la carte en dessinant des espaces.
    werase(map_win); // werase efface le contenu de la fenêtre spécifiée en remplissant la zone avec des espaces et en réinitialisant les attributs de tous les caractères à leurs valeurs par défaut.
    wnoutrefresh(map_win); // wnoutrefresh met à jour la fenêtre spécifiée en affichant les modifications apportées depuis le dernier rafraîchissement. Cela rend les changements visibles à l'écran.
}

void DrawTopUi() { // Dessine une interface utilisateur en haut de l'écran. Affiche des informations sur le jeu, le tour actuel, etc.
    werase(top_ui); //nettoie la zone
    wattron(top_ui, A_DIM); //attron pour les windows

    box(top_ui, 0, 0); // Dessine une bordure autour de la fenêtre spécifiée en utilisant les caractères de bordure par défaut. Les paramètres 0, 0 indiquent que les caractères de bordure par défaut doivent être utilisés pour les coins et les côtés.

    wattroff(top_ui, A_DIM);
    wnoutrefresh(top_ui);
}

void DrawRightUi() { // Dessine une interface utilisateur à droite de l'écran. Affiche des informations sur les unités, les ressources, etc.
    werase(right_ui);
    wattron(right_ui, A_DIM);

    box(right_ui, 0, 0);

    wattroff(right_ui, A_DIM);
    wnoutrefresh(right_ui);
}

void DrawBottomUi() {
    werase(bottom_ui);
    wattron(bottom_ui, A_DIM);

    box(bottom_ui, 0, 0);

    wattron(bottom_ui, A_BOLD);

    const char *text = "Entrer : Selectionner | Flèches : Déplacer le curseur | +/- : Zoom | Q : Quitter";
    int x = (getmaxx(bottom_ui) - strlen(text)) / 2; // Calcule la position x pour centrer le texte dans la fenêtre en soustrayant la longueur du texte de la largeur de la fenêtre et en divisant par 2.

    mvwprintw(bottom_ui, 1, x, "%s", text); // mvwprintw imprime une chaîne formatée dans la fenêtre spécifiée à la position (y, x) donnée. Ici, le texte est imprimé à la ligne 1 (deuxième ligne) et à la position x calculée pour le centrer.

    wattroff(bottom_ui, A_BOLD);
    wattroff(bottom_ui, A_DIM);

    wnoutrefresh(bottom_ui);
}

void DrawUnitUI(int x, int y) { // Dessine une interface utilisateur spécifique pour une unité à la position (x, y) sur la carte. Affiche des informations sur l'unité, ses points de vie, etc.
    if (!DetailUnit) { // Si le niveau de détail est à 0, ne rien afficher.
        return; 
    }

    int screen_x = HexaEcranX(x, y);
    int screen_y = HexaEcranY(y);

    int box_w = 15;
    int box_h = 10;

    int render_x = (screen_x + box_w > MAP_WIDTH) ? screen_x - box_w : screen_x + 1; // Si le rendu à droite du curseur dépasse la zone de la carte, on rend à gauche du curseur, sinon à droite. On ajoute 1 pour éviter de dessiner sur le curseur lui-même.
    int render_y = (screen_y - box_h < UI_HEIGHT) ? screen_y + 1 : screen_y - box_h; // Si le rendu au-dessus du curseur dépasse la zone de l'interface utilisateur en haut, on rend en dessous du curseur, sinon au-dessus. On ajoute 1 pour éviter de dessiner sur le curseur lui-même.

    mvwin(unit_win, render_y, render_x);

    werase(unit_win);
    box(unit_win, 0, 0);
    
    mvwprintw(unit_win, 1, 1, "Unit");
    mvwprintw(unit_win, 2, 1, "X:%d Y:%d", x, y);

    wnoutrefresh(unit_win);
}

void DrawTechTree(Tech* root) {
    (void)root;
    werase(tech_tree);
    box(tech_tree, 0, 0);
    mvwprintw(tech_tree, 1, 1, "Tech Tree");
    wnoutrefresh(tech_tree);
}
