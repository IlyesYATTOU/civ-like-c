#include <ncurses.h>
#include "../render.h"
#include <string.h>                                                                                                                 
#include "../../technologies.h"
#include "../../game.h"
#include "../gamestate.h"
#include "../../deplacement.h"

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


    bottom_ui = newwin(UI_BOTTOM_HEIGHT, COLS, LINES - UI_BOTTOM_HEIGHT, 0);

    map_win = newwin(MAP_HEIGHT, MAP_WIDTH, UI_HEIGHT, 0);

    unit_win = newwin(10, 15, 0, 0); //Initalise 

    int TechHeight = 0.80*LINES;
    int TechWidth = COLS;
    int TechDebY = (LINES - TechHeight) / 2;
    int TechDebX = (COLS - TechWidth) / 2;
    tech_tree = newwin(TechHeight, TechWidth, TechDebY, TechDebX); // Initialise la fenêtre de l'arbre technologique
}

void DrawBackground() { // Efface la zone de la carte en dessinant des espaces.
    werase(map_win); // werase efface le contenu de la fenêtre spécifiée en remplissant la zone avec des espaces et en réinitialisant les attributs de tous les caractères à leurs valeurs par défaut.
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


void DrawBottomUi() {
    werase(bottom_ui);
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

    int screen_x = HexaEcranX(x, y);
    int screen_y = HexaEcranY(y);

    int box_w = 18;
    int box_h = 10;

    int render_x = (screen_x + box_w > MAP_WIDTH) ? screen_x - box_w : screen_x + 1;
    int render_y = (screen_y - box_h < UI_HEIGHT) ? screen_y + 1 : screen_y - box_h;

    mvwin(unit_win, render_y, render_x);

    werase(unit_win);
    box(unit_win, 0, 0);

    mvwprintw(unit_win, 1, box_w/2 - strlen(u->name)/2, "%s", u->name);

    int max_hp = UNIT_DATA_DICT[u->type].max_hp;
    int hp = u->hp;

    mvwprintw(unit_win, 2, 1, "HP: %d/%d", hp, max_hp);

    int bar_width = box_w - 2;
    int filled = (hp * bar_width) / max_hp;

    for (int i = 0; i < bar_width; i++) {
        if (i < filled) {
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


void DrawTechBox(TechNode* tech, int x, int y) { // Dessine une boîte pour une technologie dans l'arbre technologique, en utilisant des styles différents selon le statut de la technologie (débloquée, sélectionnée, bloquée).

    if (tech->tech->status == 0) {
        wattroff(tech_tree, A_BOLD);
    } else if (tech->tech->status == 1) {
        wattron(tech_tree, A_BOLD);
    } else {
        wattron(tech_tree, A_DIM);
    }
    mvwprintw(tech_tree, y - 1, x, "+----------------------+");
    mvwprintw(tech_tree, y, x, "|                      |");
    mvwprintw(tech_tree, y + 1, x, "+----------------------+");
    
    int offset = 12 - strlen(tech->tech->name) / 2;
    mvwprintw(tech_tree, y, x + offset, "%s", tech->tech->name);
    wattron(tech_tree, A_DIM);
}


void DrawTechLink(WINDOW *win, TechNode *parent, int cameraxTech, int camerayTech) { // Dessine les liens entre une technologie parent et ses enfants dans l'arbre technologique, en tenant compte de la position de la caméra pour le décalage.
    int x1 = 2 + parent->depth * 32 + 24; 
    int y1 = 2 + parent->posY * 6; // Milieu Y de la boite parent

    x1 -= cameraxTech;
    y1 -= camerayTech;

    for (List *s = parent->tech->sons; s != NULL; s = s->next) {
        TechNode *child = FindNode(s->tech);

        int x2 = 2 + child->depth * 32; 
        int y2 = 2 + child->posY * 6; // Milieu Y de la boite enfant

        x2 -= cameraxTech; //position relative à la caméra
        y2 -= camerayTech;

        if (y1 == y2) { // Si les deux boîtes sont sur la même ligne, on trace une ligne horizontale simple
            for (int x = x1; x < x2; x++) {
                mvwaddch(win, y1, x, ACS_HLINE); //ACCS_HLINE est un caractère de ligne horizontale défini par ncurses
            }
            mvwaddch(win, y1, x2 - 1, '>'); 
        } else { // Sinon, on trace une ligne en deux segments avec un angle droit au milieu
            int midX = x1 + (x2 - x1) / 2; //
            for (int x = x1; x <= midX; x++) {
                mvwaddch(win, y1, x, ACS_HLINE);
            }
            
            int minY = y1 < y2 ? y1 : y2;
            int maxY = y1 < y2 ? y2 : y1;
            
            for (int y = minY + 1; y < maxY; y++) {
                mvwaddch(win, y, midX, ACS_VLINE);
            }
            
            if (y1 < y2) {
                mvwaddch(win, y1, midX, ACS_TTEE);
                mvwaddch(win, y2, midX, ACS_LLCORNER);
            } else {
                mvwaddch(win, y1, midX, ACS_BTEE);
                mvwaddch(win, y2, midX, ACS_ULCORNER);
            }
            
            for (int x = midX + 1; x < x2; x++) {
                mvwaddch(win, y2, x, ACS_HLINE);
            }
            mvwaddch(win, y2, x2 - 1, '>');
        }
    }
}

void DrawTechInfoInSameWin(WINDOW *win, TechNode* selected, int startX) { // Dessine les informations détaillées d'une technologie sélectionnée dans la même fenêtre que l'arbre technologique, à une position fixe à droite de la partie réservée à l'affichage de l'arbre.
    if (!selected) return;

    int x = startX + 2;
    int y = 2;

    mvwprintw(win, y++, x, "Nom: %s", selected->tech->name);
    mvwprintw(win, y++, x, "Cout: %d", selected->tech->cost);

    y++;
    mvwprintw(win, y++, x, "Description:");

    mvwprintw(win, y++, x, "%s", selected->tech->description);

    y++;
    if (selected->tech->status == 0)
        mvwprintw(win, y, x, "Statut: Bloquee");
    else if (selected->tech->status == 1)
        mvwprintw(win, y, x, "Statut: Disponible");
    else
        mvwprintw(win, y, x, "Statut: Recherchee");
}


void highlightCurrentBox(TechNode* node, int cameraxTech, int camerayTech) { // Met en surbrillance la boîte d'une technologie sélectionnée dans l'arbre technologique, en utilisant un style différent pour la différencier des autres boîtes.
    if (!node) return;

    int reelx = node->depth * 32 + 2; 
    int reely = node->posY * 6 + 2; 

    int x = reelx - cameraxTech;
    int y = reely - camerayTech;

    wattron(tech_tree, A_REVERSE);
    mvwprintw(tech_tree, y - 1, x, "+----------------------+");
    mvwprintw(tech_tree, y, x, "|                      |");
    mvwprintw(tech_tree, y + 1, x, "+----------------------+");
    
    int offset = 12 - strlen(node->tech->name) / 2;
    mvwprintw(tech_tree, y, x + offset, "%s", node->tech->name);
    wattroff(tech_tree, A_REVERSE);
}


void DrawTechTree(int cameraxTech, int camerayTech, Tech* current_tech) { // Dessine la fenêtre de l'arbre technologique. Affiche les technologies disponibles, leurs coûts, etc.
    werase(tech_tree);
    box(tech_tree, 0, 0);

    int width = getmaxx(tech_tree);
    int separationInfo = width * 0.7;

    for (int y = 1; y < getmaxy(tech_tree) - 1; y++) {
        mvwaddch(tech_tree, y, separationInfo, ACS_VLINE);
    }

    for (int i = 0; i < NodeCount; i++) { // Dessine les liens entre les technologies avant de dessiner les boîtes, pour que les lignes soient en dessous des boîtes
        if (cameraxTech >= separationInfo) continue;
        DrawTechLink(tech_tree, &nodes[i], cameraxTech, camerayTech);
    }
    
    for (int i = 0; i < NodeCount; i++) { // Dessine les boîtes pour chaque technologie
        TechNode *node = &nodes[i];

        int reelx = node->depth * 32 + 2; //32 est l'espacement horizontal entre les boîtes, 2 est la marge gauche de la fenêtre
        int reely = node->posY * 6 + 2; //6 est l'espacement vertical entre les boîtes, 2 est la marge haute de la fenêtre 

        int x = reelx - cameraxTech;
        int y = reely - camerayTech;

        if (y > 0 && y < getmaxy(tech_tree) - 1 &&
            x > 0 && x < separationInfo - 20) { //20 est la largeur approximative d'une boîte, on s'assure que la boîte est entièrement visible dans la partie gauche de la fenêtre réservée à l'affichage de l'arbre technologique
            DrawTechBox(node, x, y); 
        }

    }
    highlightCurrentBox(FindNode(current_tech), cameraxTech, camerayTech); // Met en surbrillance la boîte de la technologie actuellement sélectionnée par le joueur
    DrawTechInfoInSameWin(tech_tree, FindNode(current_tech), separationInfo); // Affiche les informations de la technologie sélectionnée dans la partie droite de la fenêtre, à partir de la position separationInfo qui sépare la partie affichant l'arbre de la partie affichant les informations détaillées
}


// void DrawTechLink(WINDOW *win, TechNode *parent, int cameraxTech, int camerayTech) { OLD VERSION
//     int x1 = 2 + parent->depth * 28 + strlen(parent->tech->name);
//     int y1 = parent->posY;

//     x1 -= cameraxTech;
//     y1 -= camerayTech;
//     for (List *s = parent->tech->sons; s != NULL; s = s->next) {
//         TechNode *child = FindNode(s->tech);

//         int x2 = 2 + child->depth * 28;
//         int y2 = child->posY;

//         x2 -= cameraxTech;
//         y2 -= camerayTech;
//         // ligne horizontale
//         for (int x = x1 + 1; x < x2; x++) {
//             mvwaddch(win, y1, x, ACS_HLINE);
//         }

//         // ligne verticale si nécessaire
//         if (y1 != y2) {
//             int minY = y1 < y2 ? y1 : y2; //si else classique mais compact ducoup 
//             int maxY = y1 < y2 ? y2 : y1;

//             for (int y = minY; y <= maxY; y++) {
//                 mvwaddch(win, y, x2 - 1, ACS_VLINE); //ligne verticale à une position fixe avant le nom de la technologie enfant
//             }
//         }
//     }
// }



// void DrawTechTree(int cameraxTech, int camerayTech) {
    
//     werase(tech_tree);
//     box(tech_tree, 0, 0);
//     for (int i = 0; i < NodeCount; i++) {
//         DrawTechLink(tech_tree, &nodes[i], cameraxTech, camerayTech);
//     }
    
//     for (int i = 0; i < NodeCount; i++) {
//         TechNode *node = &nodes[i];

//         int reelx = 2 + node->depth * 28;
//         int reely = node->posY;

//         int x = reelx - cameraxTech;
//         int y = reely - camerayTech;

//         if (y > 0 && y < getmaxy(tech_tree) - 1 &&
//             x > 0 && x < getmaxx(tech_tree) - 1) {
//             mvwprintw(tech_tree, y, x, "%s", node->tech->name);
//         }
//     }
// }
