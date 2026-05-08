#include <ncurses.h>
#include "../render.h"
#include <string.h>                                                                                                                 
#include "../../technologies.h"
#include "../../game.h"
#include "../../unit.h"
#include "../gamestate.h"
#include "../../deplacement.h"
#include "adminmode.h"

#define TECH_BOX_W 26
#define TECH_BOX_H 5
#define TECH_SPACING_X 32
#define TECH_SPACING_Y 7

WINDOW *top_ui = NULL; // Fenêtre pour la zone de l'interface utilisateur en haut de l'écran NULL indique que la fenêtre n'est pas encore créée.
WINDOW *right_ui = NULL;
WINDOW *bottom_ui = NULL;
WINDOW *map_win = NULL;
WINDOW *unit_win = NULL;
WINDOW *tech_tree = NULL;
WINDOW *city_win = NULL;

char bottom_msg[512] = "";
int bottom_msg_timer = 0;

void SetBottomMessage(const char* msg, int timer_duration) {
    strncpy(bottom_msg, msg, sizeof(bottom_msg) - 1);
    bottom_msg[sizeof(bottom_msg) - 1] = '\0';
    bottom_msg_timer = timer_duration;
}

void InitUI() { // Initialise les fenêtres pour l'interface utilisateur. Si les fenêtres existent déjà, elles sont détruites avant d'être recréées avec les nouvelles dimensions calculées dans ComputeLayout().
    if (top_ui) delwin(top_ui); // delwin detruit une fenetre et free 
    if (right_ui) delwin(right_ui);
    if (bottom_ui) delwin(bottom_ui);
    if (map_win) delwin(map_win);
    if (unit_win) delwin(unit_win);
    if (tech_tree) delwin(tech_tree);
    if (city_win) delwin(city_win);
    
    top_ui = newwin(UI_HEIGHT, COLS, 0, 0); // newwin cree une fenetre avec comme parametres la hauteur, la largeur, la position y et la position x de la fenetre


    bottom_ui = newwin(UI_BOTTOM_HEIGHT, COLS, LINES - UI_BOTTOM_HEIGHT, 0);

    map_win = newwin(MAP_HEIGHT, MAP_WIDTH, UI_HEIGHT, 0);

    unit_win = newwin(10, 15, 0, 0); //Initalise la fenêtre de l'unité  
    city_win = newwin(MAP_HEIGHT, MAP_WIDTH/2, UI_HEIGHT, MAP_WIDTH/2); // Initialise la fenêtre de la ville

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

    if (AdminModeIsEnabled()) {
        wattron(top_ui, A_BOLD);
        mvwprintw(top_ui, y, 2, "ADMIN");
        wattroff(top_ui, A_BOLD);
    }
    
}   


void DrawBottomUi() {
    werase(bottom_ui);
    box(bottom_ui, 0, 0);

    if (bottom_msg_timer > 0) {
        mvwprintw(bottom_ui, 1, 2, "%s", bottom_msg);
        bottom_msg_timer--;
    } 
    else {
        if (currentState == STATE_MAP) {
            if (AdminModeIsEnabled()) {
                mvwprintw(bottom_ui, 1,
                    COLS/2 - strlen("Fleches: Deplacer | T: Arbre tech | Espace/N: Fin du tour | A: Admin | G: +Or | S: +Science | I: Inspect | P: TP")/2,
                    "Fleches: Deplacer | T: Arbre tech | Espace/N: Fin du tour | A: Admin | G: +Or | S: +Science | I: Inspect | P: TP");
            } else {
                mvwprintw(bottom_ui, 1,
                    COLS/2 - strlen("Fleches: Deplacer | T: Arbre tech | Espace/N: Fin du tour | A: Admin")/2,
                    "Fleches: Deplacer | T: Arbre tech | Espace/N: Fin du tour | A: Admin");
            }
        }
        else if (currentState == STATE_UNIT_MENU) {
            mvwprintw(bottom_ui, 1,
                COLS/2 - strlen("Enter : Selectionner | Echap : Annuler")/2,
                "Enter : Selectionner | Echap : Annuler");
        }
        else if (currentState == STATE_TECH) {
            mvwprintw(bottom_ui, 1,
                COLS/2 - strlen("Enter : debloquer | Echap : retour")/2,
                "Enter : debloquer | Echap : retour");
        }
    }

    wrefresh(bottom_ui);
}

void DrawUnitUI(int x, int y, Map* map) {

    if (currentState != STATE_UNIT_MENU)
        return;

    if (map->cases[y][x].unit == NULL)
        return;

    Unit* u = map->cases[y][x].unit;

    int screen_x = HexaEcranX(x);
    int screen_y = HexaEcranY(x, y);

    int box_w = 18;
    int box_h = 10;

    int render_x = (screen_x + box_w > MAP_WIDTH) ? screen_x - box_w : screen_x + 1;
    int render_y = (screen_y - box_h < UI_HEIGHT) ? screen_y + 1 : screen_y - box_h;

    mvwin(unit_win, render_y, render_x);

    werase(unit_win);
    box(unit_win, 0, 0);

    mvwprintw(unit_win, 1, box_w/2 - strlen(u->name), "%s", u->name);

    int max_hp = unit_table[u->type].pv;
    int hp = u->hp;

    mvwprintw(unit_win, 2, 1, "HP: %d/%d", hp, max_hp);

    int bar_width = box_w - 2;
    int filled = (hp * bar_width) / max_hp;

    for (int i = 0; i < bar_width - 3; i++) {
        if (i < filled) {
            wattron(unit_win, COLOR_PAIR(COLOR_GREEN));
            mvwprintw(unit_win, 3, i + 1, "█");
            wattroff(unit_win, COLOR_PAIR(COLOR_GREEN));
        } else {
            wattron(unit_win, A_DIM);
            mvwprintw(unit_win, 3, i +1 , "░");
            wattroff(unit_win, A_DIM);
        }
    }

    mvwprintw(unit_win, 4, 1, "Atk:%d Def:%d", u->attack, u->defense);
    mvwprintw(unit_win, 5, 1, "MP : %d", u->pm);

    int menu_y = box_h - 3;

    if (UnitMenuSelection == 0) wattron(unit_win, A_REVERSE);
    mvwprintw(unit_win, menu_y, 1, "Se deplacer");
    wattroff(unit_win, A_REVERSE);

    if (UnitMenuSelection == 1) wattron(unit_win, A_REVERSE);
    mvwprintw(unit_win, menu_y + 1, 1, "Attaquer");
    wattroff(unit_win, A_REVERSE);

    
}


void DrawCityUi(int x, int y, Map* map) {
    if (map == NULL || city_win == NULL) return;
    if (map->cases[y][x].ville == NULL)
        return;

    Ville* v = map->cases[y][x].ville;
    werase(city_win);
    box(city_win, 0, 0);

    mvwprintw(city_win, 1, (getmaxx(city_win) - (int)strlen("Ville")) / 2, "Ville");

    mvwprintw(city_win, 2, 1, "Stats :");
    mvwprintw(city_win, 3, 1, "Population: %d", v->population);
    mvwprintw(city_win, 4, 1, "Nourriture: %d", v->food_total);
    mvwprintw(city_win, 5, 1, "Production: %d", v->production); //produciton est la production totale de la ville
    mvwprintw(city_win, 6, 1, "Science produite: %d", v->science_tour);

    for (int i = 0; i < MAP_WIDTH/2 - 2; i++) {
        mvwaddch(city_win, 7, i + 1, ACS_HLINE);
    }

    mvwprintw(city_win, 8, 1, "Batiment :");
    if (v->batiments) {
        Batiments* b = v->batiments;
        int line = 9;
        if (b->caserne) {
            mvwprintw(city_win, line++, 2, "%s", b->caserne ? "Caserne" : "Aucun batiment cree");
        }
        if (b->grenier) {
            mvwprintw(city_win, line++, 2, "%s", b->grenier ? "Grenier" : "Aucun batiment cree");
        }
        if (b->atelier) {
            mvwprintw(city_win, line++, 2, "%s", b->atelier ? "Atelier" : "Aucun batiment cree");
        }
        if (b->biblioteque) {
            mvwprintw(city_win, line++, 2, "%s", b->biblioteque ? "Bibliotheque" : "Aucun batiment cree");
        }
        if (b->marche) {
            mvwprintw(city_win, line++, 2, "%s", b->marche ? "Marche" : "Aucun batiment cree");
        }
        if (b->muraille) {
            mvwprintw(city_win, line++, 2, "%s", b->muraille ? "Muraille" : "Aucun batiment cree");
        }
    } else {
        mvwprintw(city_win, 9, 2, "Aucun batiment cree");
    }

    for (int i = 0; i < MAP_WIDTH/2 - 2; i++) {
        mvwaddch(city_win, 14, i + 1, ACS_HLINE);
    }

    mvwprintw(city_win, 15, 1, "Projet :");
    if (v->projet) {
        mvwprintw(city_win, 16, 2, "%s", v->projet->type ==  Projet_Colon ? "Creation d'un colon" : 
                                    v->projet->type == Projet_Guerrier ? "Creation d'un Guerrier" : 
                                    v->projet->type == Projet_Atelier ? "Creation d'un Atelier" : 
                                    v->projet->type == Projet_Biblioteque ? "Creation d'une Bibliotheque" :
                                    v->projet->type == Projet_Marche ? "Creation d'un Marche" :
                                    v->projet->type == Projet_Caserne ? "Creation d'une Caserne" :
                                    v->projet->type == Projet_Muraille ? "Creation d'une Muraille" :
                            
                                    "Aucun projet en cours");

        int progress = v->production_tour;
        int percent = (v->projet->cout > 0) ? (progress * 100) / v->projet->cout : 0;
        if (percent < 0) percent = 0;
        if (percent > 100) percent = 100;
        mvwprintw(city_win, 17, 2, "Progression: %d%%/%d", percent, v->projet->cout);

        int bar_width = MAP_WIDTH - 2;
        int filled = (v->projet->cout > 0) ? (progress * bar_width) / v->projet->cout : 0;
        if (filled < 0) filled = 0;
        if (filled > bar_width) filled = bar_width;

        for (int i = 0; i < bar_width - 2; i++) {
            if (i < filled) {
                wattron(city_win, COLOR_PAIR(COLOR_GREEN));
                mvwprintw(city_win, 18, i + 1, "█");
                wattroff(city_win, COLOR_PAIR(COLOR_GREEN));
            } else {
                wattron(city_win, A_DIM);
                mvwprintw(city_win, 18, i + 1 , "░");
                wattroff(city_win, A_DIM);
            }
        }

        mvwprintw(city_win, 25, 2, "Entretien: %d", v->projet->entretien);
    } else {
        mvwprintw(city_win, 16, 2, "Aucun projet en cours");
    }
}

void DrawCityOutline(Map* map) {
    if (map == NULL || city_win == NULL) return;
}


void DrawMoveOverlay(int x, int y, int xvoulu, int yvoulu, Map* map) {
    if (currentState != STATE_MOVE)
        return;
    Unit* u = map->cases[y][x].unit;
    if (u == NULL) return;
    Noeux* path = AStar(map, x, y, xvoulu, yvoulu, u->pm);
    if (path == NULL) return;
    Point resultpath[Hauteur*Largeur];
    int len = ReturnChemin(path, resultpath);
    for (int i = 0; i < len; i++) {
        int x = resultpath[i].x;
        int y = resultpath[i].y;
        wattron(map_win, COLOR_PAIR(COLOR_PAIR_CURSOR));
        mvwaddch(map_win, HexaEcranY(x, y) + HEX_H/2, HexaEcranX(x) + HEX_W/2, '-');
        wattron(map_win, COLOR_PAIR(COLOR_PAIR_CURSOR));
    }
}


void DrawTechBox(TechNode* node, int x, int y) {
    Tech* tech = node->tech;

    wattrset(tech_tree, A_NORMAL); //reset

    if (is_unlocked(tech)) {
        wattron(tech_tree, COLOR_PAIR(COLOR_GREEN) | A_BOLD);
    } 
    else if (is_unlockable(tech)) {
        wattron(tech_tree, COLOR_PAIR(COLOR_YELLOW));
    } 
    else {
        wattron(tech_tree, COLOR_PAIR(COLOR_RED) | A_DIM);
    }


    mvwaddch(tech_tree, y, x, ACS_ULCORNER); //dessin de box 
    mvwhline(tech_tree, y, x + 1, ACS_HLINE, TECH_BOX_W - 2);
    mvwaddch(tech_tree, y, x + TECH_BOX_W - 1, ACS_URCORNER);

    for (int i = 1; i < TECH_BOX_H - 1; i++) {
        mvwaddch(tech_tree, y + i, x, ACS_VLINE);
        mvwaddch(tech_tree, y + i, x + TECH_BOX_W - 1, ACS_VLINE);
    }

    mvwaddch(tech_tree, y + TECH_BOX_H - 1, x, ACS_LLCORNER);
    mvwhline(tech_tree, y + TECH_BOX_H - 1, x + 1, ACS_HLINE, TECH_BOX_W - 2);
    mvwaddch(tech_tree, y + TECH_BOX_H - 1, x + TECH_BOX_W - 1, ACS_LRCORNER);


    int len = strlen(tech->name);
    int tx = x + (TECH_BOX_W - len) / 2;
    mvwprintw(tech_tree, y + 2, tx, "%s", tech->name);

    wattroff(tech_tree, A_BOLD | A_DIM);
    wattrset(tech_tree, A_NORMAL);
}

void DrawTechLink(WINDOW *win, TechNode *parent, int camX, int camY) {
    wattrset(tech_tree, A_NORMAL);
    int x1 = parent->depth * TECH_SPACING_X + TECH_BOX_W;
    int y1 = parent->posY * TECH_SPACING_Y + TECH_BOX_H / 2;

    x1 -= camX;
    y1 -= camY;

    for (List *s = parent->tech->sons; s; s = s->next) {
        Tech *childTech = *(Tech**)s->data;
        TechNode *child = FindNode(childTech);

        int x2 = child->depth * TECH_SPACING_X;
        int y2 = child->posY * TECH_SPACING_Y + TECH_BOX_H / 2;

        x2 -= camX;
        y2 -= camY;

        int midX = x1 + (x2 - x1) / 2;

       
        for (int x = x1; x < midX; x++)
            mvwaddch(win, y1, x, ACS_HLINE);

       
        int minY = (y1 < y2) ? y1 : y2;
        int maxY = (y1 < y2) ? y2 : y1;

        for (int y = minY; y <= maxY; y++)
            mvwaddch(win, y, midX, ACS_VLINE);

      
        for (int x = midX; x < x2; x++)
            mvwaddch(win, y2, x, ACS_HLINE);

    
        mvwaddch(win, y2, x2, '>');
    }
    wattrset(tech_tree, A_NORMAL);
}
void DrawTechInfoInSameWin(WINDOW *win, TechNode* selected, int startX) { // Dessine les informations détaillées d'une technologie sélectionnée dans la même fenêtre que l'arbre technologique, à une position fixe à droite de la partie réservée à l'affichage de l'arbre.
    if (!selected) return;
    wattrset(tech_tree, A_NORMAL);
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
    else {
        mvwprintw(win, y, x, "Statut: Indisponible");
        mvwprintw(win, y + 1, x, "Debloquez les pre-requis pour la rendre disponible.");
    }
        wattrset(tech_tree, A_NORMAL);
}



void highlightCurrentBox(TechNode* node, int camX, int camY) {
    if (!node) return;

    int x = node->depth * TECH_SPACING_X - camX;
    int y = node->posY * TECH_SPACING_Y - camY;

    wattrset(tech_tree, A_REVERSE);

    for (int i = 1; i < TECH_BOX_H - 1; i++) {
        for (int j = 1; j < TECH_BOX_W - 1; j++) {
            mvwaddch(tech_tree, y + i, x + j, ' ');
        }
    }

    
    int len = strlen(node->tech->name);
    int tx = x + (TECH_BOX_W - len) / 2;
    mvwprintw(tech_tree, y + 2, tx, "%s", node->tech->name);

    wattrset(tech_tree, A_NORMAL);
}

void DrawTechTree(int camX, int camY, Tech* current) {
    werase(tech_tree);
    box(tech_tree, 0, 0);

    int width = getmaxx(tech_tree);
    int split = width * 0.7;

   
    for (int y = 1; y < getmaxy(tech_tree) - 1; y++) //separation 
        mvwaddch(tech_tree, y, split, ACS_VLINE);

    
    for (int i = 0; i < NodeCount; i++) //les liens first
        DrawTechLink(tech_tree, &nodes[i], camX, camY);

    
    for (int i = 0; i < NodeCount; i++) { //les boxs
        TechNode *n = &nodes[i];

        int x = n->depth * TECH_SPACING_X - camX;
        int y = n->posY * TECH_SPACING_Y - camY;

        if (x > 0 && x < split - TECH_BOX_W &&
            y > 0 && y < getmaxy(tech_tree) - TECH_BOX_H) {
                if (is_unlocked(n->tech)) {
                    wattron(tech_tree, COLOR_PAIR(COLOR_GREEN) | A_BOLD);
                } 
                else if (is_unlockable(n->tech)) {
                    wattron(tech_tree, COLOR_PAIR(COLOR_YELLOW));
                } 
                else {
                    wattron(tech_tree, COLOR_PAIR(COLOR_RED) | A_DIM);
                }
            DrawTechBox(n, x, y);
        }
    }

    TechNode *currentNode = FindNode(current);
    highlightCurrentBox(currentNode, camX, camY); /// Met en surbrillance la technologie actuellement sélectionnée
    DrawTechInfoInSameWin(tech_tree, currentNode, split); // Affiche les informations détaillées de la technologie sélectionnée dans la partie droite de la fenêtre
}

int ConfirmMenu(WINDOW* win, const char* message) {
    int width = strlen(message) + 10;
    int height = 5;
    int startX = (getmaxx(win) - width) / 2;
    int startY = (getmaxy(win) - height) / 2;

    WINDOW* confirmWin = newwin(height, width, startY, startX);
    box(confirmWin, 0, 0);

    mvwprintw(confirmWin, 1, 2, "%s", message);
    mvwprintw(confirmWin, 2, 2, "O: confirmer | N: annuler");

    wrefresh(confirmWin);

    int ch = wgetch(confirmWin); // Utiliser qu'un seul wgetch

    delwin(confirmWin);

    if (ch == 'O' || ch == 'o') {
        return 1;
    }
    return 0;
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
