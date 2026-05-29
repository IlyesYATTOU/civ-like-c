#include <ncurses.h>
#include "../render.h"
#include "camera.h"
#include <string.h>                                                                                                                 
#include <wchar.h>
#include "../../technologies.h"
#include "../../game.h"
#include "../../unit.h"
#include "../gamestate.h"
#include "../../deplacement.h"
#include "adminmode.h"
#include "../../building.h"

WINDOW *top_ui = NULL; // Fenêtre pour la zone de l'interface utilisateur en haut de l'écran NULL indique que la fenêtre n'est pas encore créée.
WINDOW *right_ui = NULL;
WINDOW *bottom_ui = NULL;
WINDOW *map_win = NULL;
WINDOW *unit_win = NULL;
WINDOW *tech_tree = NULL;
WINDOW *city_win = NULL;
WINDOW *createunit_win = NULL;
WINDOW *WinorLoseScreen = NULL;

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
    if (createunit_win) delwin(createunit_win);

    top_ui = newwin(UI_HEIGHT, COLS, 0, 0); // newwin cree une fenetre avec comme parametres la hauteur, la largeur, la position y et la position x de la fenetre


    bottom_ui = newwin(UI_BOTTOM_HEIGHT, COLS, LINES - UI_BOTTOM_HEIGHT, 0);

    map_win = newwin(MAP_HEIGHT, MAP_WIDTH, UI_HEIGHT, 0);

    unit_win = newwin(10, 15, 0, 0); //Initalise la fenêtre de l'unité  
    city_win = newwin(MAP_HEIGHT, MAP_WIDTH/2, UI_HEIGHT, MAP_WIDTH/2); // Initialise la fenêtre de la ville

    int create_h = 28; // augmenté pour accueillir les ASCII art plus grands
    int create_w = 100; // largeur augmentée
    if (create_h > LINES - 2) create_h = LINES - 2;
    if (create_w > COLS - 2) create_w = COLS - 2;
    int create_y = (LINES - create_h) / 2;
    int create_x = (COLS - create_w) / 2;
    createunit_win = newwin(create_h, create_w, create_y, create_x); // Initialise la fenêtre de création d'unité

    int TechHeight = MAP_HEIGHT;
    int TechWidth = MAP_WIDTH;
    int TechDebY = UI_HEIGHT;
    int TechDebX = 0;
    
    tech_tree = newwin(TechHeight, TechWidth, TechDebY, TechDebX); // Initialise la fenêtre de l'arbre technologique

    int tech_view_w = TechWidth - TECH_TREE_INFO_WIDTH - 2;
    int tech_view_h = TechHeight - 2;
    if (tech_view_w < 1) tech_view_w = 1;
    if (tech_view_h < 1) tech_view_h = 1;
    CameraInitTech(tech_view_w, tech_view_h);

    WinorLoseScreen = newwin(LINES, COLS, 0, 0); // Initialise la fenêtre d'écran de victoire/défaite

}

void DrawBackground() { // Efface la zone de la carte en dessinant des espaces.
    werase(map_win); // werase efface le contenu de la fenêtre spécifiée en remplissant la zone avec des espaces et en réinitialisant les attributs de tous les caractères à leurs valeurs par défaut.
}

void DrawLosingOrWiningScreen() { // Affiche un écran de victoire ou de défaite en fonction de la variable LoosingorWiningScreen
    werase(WinorLoseScreen);
    box(WinorLoseScreen, 0, 0);

    if (LoosingorWiningScreen == 1) {
        mvwprintw(WinorLoseScreen, LINES/2, (COLS - strlen("VICTOIRE !"))/2, "VICTOIRE !");

        int current_score = 0;
        char score_msg[50];
        snprintf(score_msg, sizeof(score_msg), "Score: %d", current_score);
        mvwprintw(WinorLoseScreen, LINES/2 + 1, (COLS - strlen(score_msg))/2, "%s", score_msg);

    } else if (LoosingorWiningScreen == 2) {
        mvwprintw(WinorLoseScreen, LINES/2, (COLS - strlen("DEFAITE..."))/2, "DEFAITE...");
        int current_score = 0;
        char score_msg[50];
        snprintf(score_msg, sizeof(score_msg), "Score: %d", current_score);
        mvwprintw(WinorLoseScreen, LINES/2 + 1, (COLS - strlen(score_msg))/2, "%s", score_msg);
    }

    wrefresh(WinorLoseScreen);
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
        else if (currentState == STATE_CREATEUNIT_MENU) {
            mvwprintw(bottom_ui, 1,
                COLS/2 - strlen("Gauche/Droite : Confirmer ou annuler | Haut/Bas : changer d'unite | Enter : valider")/2,
                "Gauche/Droite : Confirmer ou annuler | Haut/Bas : changer d'unite | Enter : valider");
        }
        else if (currentState == STATE_BUILDING_MENU) {
            mvwprintw(bottom_ui, 1,
                COLS/2 - strlen("Gauche/Droite : Confirmer ou annuler | Haut/Bas : changer de batiment | Enter : valider")/2,
                "Gauche/Droite : Confirmer ou annuler | Haut/Bas : changer de batiment | Enter : valider");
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

    if (u->type == COLON) {
        if(UnitMenuSelection == 0) wattron(unit_win, A_REVERSE);
        mvwprintw(unit_win, menu_y -1, 1, "Coloniser");
        wattroff(unit_win, A_REVERSE);
    }

    if (UnitMenuSelection == 1) wattron(unit_win, A_REVERSE);
    mvwprintw(unit_win, menu_y, 1, "Se deplacer");
    wattroff(unit_win, A_REVERSE);

    if (UnitMenuSelection == 2) wattron(unit_win, A_REVERSE);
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

        int progress = v->production;

        mvwprintw(city_win, 17, 2, "Progression: %d/%d", progress, v->projet->cout);

        int bar_width = MAP_WIDTH/2 - 2;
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


    mvwprintw(city_win, MAP_HEIGHT-4, 1, "Actions :");
    if (CityMenuSelection == 0) wattron(city_win, A_REVERSE);
    mvwprintw(city_win, MAP_HEIGHT-3, 2, "Produire une unite");
    wattroff(city_win, A_REVERSE);
    if (CityMenuSelection == 1) wattron(city_win, A_REVERSE);
    mvwprintw(city_win, MAP_HEIGHT-2, 2, "Construire un batiment");
    wattroff(city_win, A_REVERSE);
}

void DrawCityOutline(Map* map) {
    if (map == NULL || city_win == NULL) return;
}


void DrawMoveOverlay(int x, int y, int xvoulu, int yvoulu, Map* map) {
    if (currentState != STATE_MOVE)
        return;
    Unit* u = map->cases[y][x].unit;
    if (u == NULL) return;
    Noeux* path = AStar(map, x, y, xvoulu, yvoulu, u->pm, u->ally);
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

static int TechCellVisible(int x, int y, int split, int height) {
    return x > 0 && x < split && y > 0 && y < height - 1;
}

static int TechIsRootNode(TechNode* node) {
    return node != NULL && node->depth == 0;
}


void DrawTechBox(WINDOW *win, TechNode* node, int x, int y, int selected) {
    Tech* tech = node->tech;
    int win_h = getmaxy(win);
    int win_w = getmaxx(win);
    int split = win_w - TECH_TREE_INFO_WIDTH;
    if (split < TECH_BOX_W + 4) {
        split = win_w / 2;
    }
    if (split < TECH_BOX_W + 4) {
        split = TECH_BOX_W + 4;
    }

    wattrset(win, A_NORMAL);

    if (tech == current_tech && selected) {
        wattron(win, A_REVERSE | COLOR_PAIR(TECH_PAIR_CURRENT) | A_BOLD);
    } else if (selected) {
        wattron(win, A_REVERSE | A_BOLD);
    } else if (tech == current_tech) {
        wattron(win, COLOR_PAIR(TECH_PAIR_CURRENT));
    } else if (is_unlocked(tech)) {
        wattron(win, COLOR_PAIR(TECH_PAIR_UNLOCKED) | A_BOLD);
    } else if (is_unlockable(tech)) {
        wattron(win, COLOR_PAIR(TECH_PAIR_AVAILABLE) | A_BOLD);
    } else {
        wattron(win, COLOR_PAIR(TECH_PAIR_LOCKED) | A_DIM);
    }


    if (TechCellVisible(x, y, split, win_h)) {
        mvwaddch(win, y, x, ACS_ULCORNER);
    }
    for (int j = 1; j < TECH_BOX_W - 1; j++) {
        if (TechCellVisible(x + j, y, split, win_h)) {
            mvwaddch(win, y, x + j, ACS_HLINE);
        }
    }
    if (TechCellVisible(x + TECH_BOX_W - 1, y, split, win_h)) {
        mvwaddch(win, y, x + TECH_BOX_W - 1, ACS_URCORNER);
    }

    
    for (int i = 1; i < TECH_BOX_H - 1; i++) {
        if (TechCellVisible(x, y + i, split, win_h)) {
            mvwaddch(win, y + i, x, ACS_VLINE);
        }
        if (TechCellVisible(x + TECH_BOX_W - 1, y + i, split, win_h)) {
            mvwaddch(win, y + i, x + TECH_BOX_W - 1, ACS_VLINE);
        }

        for (int j = 1; j < TECH_BOX_W - 1; j++) {
            if (TechCellVisible(x + j, y + i, split, win_h)) {
                mvwaddch(win, y + i, x + j, ' ');
            }
        }
    }


    if (TechCellVisible(x, y + TECH_BOX_H - 1, split, win_h)) {
        mvwaddch(win, y + TECH_BOX_H - 1, x, ACS_LLCORNER);
    }
    for (int j = 1; j < TECH_BOX_W - 1; j++) {
        if (TechCellVisible(x + j, y + TECH_BOX_H - 1, split, win_h)) {
            mvwaddch(win, y + TECH_BOX_H - 1, x + j, ACS_HLINE);
        }
    }
    if (TechCellVisible(x + TECH_BOX_W - 1, y + TECH_BOX_H - 1, split, win_h)) {
        mvwaddch(win, y + TECH_BOX_H - 1, x + TECH_BOX_W - 1, ACS_LRCORNER);
    }


    int len = (int)strlen(tech->name);
    int tx = x + (TECH_BOX_W - len) / 2;
    int ty = y + TECH_BOX_H / 2;

    if (TechCellVisible(tx, ty, split, win_h)) {
        mvwprintw(win, ty, tx, "%s", tech->name);
    }

    wattroff(win, A_REVERSE | A_BOLD | A_DIM);
    wattrset(win, A_NORMAL);
}

void DrawTechLink(WINDOW *win, TechNode *parent, int camX, int camY) {
    wattrset(win, A_NORMAL);
    int win_h = getmaxy(win);
    int win_w = getmaxx(win);
    int split = win_w - TECH_TREE_INFO_WIDTH;
    if (split < TECH_BOX_W + 4) {
        split = win_w / 2;
    }
    if (split < TECH_BOX_W + 4) {
        split = TECH_BOX_W + 4;
    }

    int parent_x = parent->depth * TECH_SPACING_X - camX + TECH_TREE_MARGIN_X;
    int parent_y = parent->posY * TECH_SPACING_Y - camY + TECH_TREE_MARGIN_Y;

    int x1 = parent_x + TECH_BOX_W;
    int y1 = parent_y + TECH_BOX_H / 2;

    for (List *s = parent->tech->sons; s; s = s->next) {
        Tech *childTech = *(Tech**)s->data;
        TechNode *child = FindNode(childTech);
        if (child == NULL) continue;

        int child_x = child->depth * TECH_SPACING_X - camX + TECH_TREE_MARGIN_X;
        int child_y = child->posY * TECH_SPACING_Y - camY + TECH_TREE_MARGIN_Y;

        int x2 = child_x;
        int y2 = child_y + TECH_BOX_H / 2;

        int midX = x1 + (x2 - x1) / 2;

        for (int x = x1; x < midX; x++) {
            if (TechCellVisible(x, y1, split, win_h)) {
                mvwaddch(win, y1, x, ACS_HLINE);
            }
        }

        int minY = (y1 < y2) ? y1 : y2;
        int maxY = (y1 < y2) ? y2 : y1;

        for (int y = minY; y <= maxY; y++) {
            if (TechCellVisible(midX, y, split, win_h)) {
                mvwaddch(win, y, midX, ACS_VLINE);
            }
        }

        for (int x = midX; x < x2; x++) {
            if (TechCellVisible(x, y2, split, win_h)) {
                mvwaddch(win, y2, x, ACS_HLINE);
            }
        }

        if (TechCellVisible(x2, y2, split, win_h)) {
            mvwaddch(win, y2, x2, ACS_RARROW);
        }
    }

    wattrset(win, A_NORMAL);
}

static void DrawHuntAsciiArt(WINDOW* win, int startX) {
    static const wchar_t* art[] = {
        L"⠀⠀⠀⠀⣤⣤⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣠⣴⠊",
        L"⠀⠀⠀⢰⣏⠉⠀⠀⢀⣀⣀⣀⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⣶⣾⣿⡿⠁⠀",
        L"⠀⠀⠀⠀⠙⠛⠛⠛⠛⠛⠛⠻⢿⣿⣶⣄⠀⠀⠀⠀⠀⠀⠀⣺⣿⣿⠟⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠈⠢⠀⠀⠀⠀⠀⠀⠙⢿⣿⣧⠀⠀⠀⢀⡠⠚⠁⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠑⢄⠀⠀⠀⠀⠀⠘⣿⣿⣧⢀⠴⠋⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠡⡀⠀⠀⠀⠀⢻⣿⣿⣿⣄⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠠⡌⣠⠠⢀⡠⠺⣹⣿⣿⣿⣷⣦⡀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠀⢈⡽⡋⠉⠁⠉⠈⠉⠙⠻⣿⣷⡄⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⠞⠁⠀⠈⠢⡀⠀⠀⠀⠀⠀⠹⣿⡇⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⢀⡤⠞⠁⠀⠀⠀⠀⠀⠐⢄⠀⠀⠀⠀⠀⣿⡇⠀⠀⠀⠀⠀⠀",
        L"⠀⢀⣴⣾⣶⣶⠋⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠡⡀⠀⠀⢠⣿⠁⠀⠀⠀⠀⠀⠀",
        L"⠴⠿⢿⣿⣿⡿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠀⠀⣾⠃⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⢸⡿⠋⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠑⢿⣄⢴⣶⠀⠀⠀⠀⠀"
    };

    int art_count = (int)(sizeof(art) / sizeof(art[0]));
    int win_h = getmaxy(win);
    int x = startX + 2;
    int y = win_h - art_count - 2;

    if (y < 1) {
        y = 1;
    }

    for (int i = 0; i < art_count && y + i < win_h - 1; i++) {
        mvwprintw(win, y + i, x, "%ls", art[i]);
    }
}

static void DrawWritingAsciiArt(WINDOW* win, int startX) {
    static const wchar_t* art[] = {
        L"                          ⡀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣴⠃⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣤⣴⢾⣿⣿⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣾⣿⠿⣹⣿⣿⠏⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢰⣿⣿⢫⣾⣿⣿⡯⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣽⣿⣗⣾⣿⣿⠏⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"            ⣿⣿⣾⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀   ",
        L"            ⣙⣷⣿⡿⠋⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"             ⠩⣟⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"            ⠈⣿⣿⣿⠉⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀  ⣰⣺⣿⣿⣿⣷⣆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀  ⢰⣏⣿⣿⣿⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀  ⠉⠉⠉⠉⠉⠉⠁⠀⠀⠀⠀⠀⠀⠀⠀"
    };

    int art_count = (int)(sizeof(art) / sizeof(art[0]));
    int win_h = getmaxy(win);
    int x = startX + 2;
    int y = win_h - art_count - 2;

    if (y < 1) {
        y = 1;
    }

    for (int i = 0; i < art_count && y + i < win_h - 1; i++) {
        mvwprintw(win, y + i, x, "%ls", art[i]);
    }
}

static void DrawCraftAsciiArt(WINDOW* win, int startX) {
    static const wchar_t* art[] = {
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⠑⠒⠢⠤⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀ ⡇⠀⠀⠀⢠⠃⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⠀⠀⠀⠀⡌⠉⠒⠒⠤⢄⣀⡀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⣆⠀ ⡇⠀⠀⠀⢰⠉⠑⠒⠠⠤⣀⣀⠈⡹⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠠⣤⣈⠓⠀⠀⠉⠑⠒⠊⡤⠞⠁⠀⠀⠀⠀⠉⠁⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣀⣀⣀⣀⣀⣀⣀⣀⣘⣋⡉⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⡏⠉⠉⠉⠉⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡏⠉⢹⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠈⠢⢄⣀⠀⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣇⣀⣸⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠉⠓⣲⠒⠒⠒⠒⠒⠒⠒⢲⠒⠃⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⣇⣀⣀⣀⣀⣀⣀⣀⣈⣇⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠓⠒⠒⠒⠒⠒⠒⠒⠒⠒⠒⠃⠀⠀⠀⠀⠀⠀⠀⠀⠀"
    };

    int art_count = (int)(sizeof(art) / sizeof(art[0]));
    int win_h = getmaxy(win);
    int x = startX + 2;
    int y = win_h - art_count - 2;

    if (y < 1) {
        y = 1;
    }

    for (int i = 0; i < art_count && y + i < win_h - 1; i++) {
        mvwprintw(win, y + i, x, "%ls", art[i]);
    }
}

static void DrawMasonryAsciiArt(WINDOW* win, int startX) {
    static const wchar_t* art[] = {
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⡖⡖⠒⠒⠒⠒⡖⠒⠒⠒⢲⠒⠒⠒⠒⢲⠒⠒⠒⠒⢲⢲⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⡗⠓⠒⢲⠒⠒⠓⠒⢶⠒⠚⠒⠒⡖⠒⠚⠒⠒⡖⠒⠚⢺⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⡧⡤⠤⠼⠤⠤⡤⠤⠼⠤⢤⠤⠤⠧⠤⢤⠤⠤⠧⠤⢤⢼⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⡧⠧⠤⢤⠤⠤⠧⠤⢤⠤⠼⠤⠤⡤⠤⠼⠤⠤⡤⠤⠼⢼⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⡧⡤⠤⠼⠤⠤⡤⠤⠼⠤⢤⠤⠤⠧⠤⢤⠤⠤⠧⠤⢤⢼⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⣇⣇⣀⣀⣀⣀⣇⣀⣀⣀⣸⣀⣀⣀⣀⣸⣀⣀⣀⣀⣸⣸⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⣇⣀⣀⣸⣀⣀⣀⣀⣸⣀⣀⣀⣀⣇⣀⣀⣀⣀⣇⣀⣀⣸⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀"
    };

    int art_count = (int)(sizeof(art) / sizeof(art[0]));
    int win_h = getmaxy(win);
    int x = startX + 2;
    int y = win_h - art_count - 2;

    if (y < 1) {
        y = 1;
    }

    for (int i = 0; i < art_count && y + i < win_h - 1; i++) {
        mvwprintw(win, y + i, x, "%ls", art[i]);
    }
}

static void DrawAgricultureAsciiArt(WINDOW* win, int startX) {
    static const wchar_t* art[] = {
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣰⠟⠻⣆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⠀⠀⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣶⠶⢶⣿⣆⣰⣿⡶⠶⣶⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢹⣆⠀⠈⢿⡿⠁⠀⣰⡏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣾⠿⠷⣶⣼⣧⣶⠾⠿⣷⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠹⣆⠀⠈⢿⡿⠁⠀⣰⡏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣾⠻⠷⣶⣾⣷⣶⠾⠟⣷⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠹⣇⠀⠈⢿⡿⠁⠀⣸⠏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠙⠻⠶⢾⡷⠶⠟⠋⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀"
    };

    int art_count = (int)(sizeof(art) / sizeof(art[0]));
    int win_h = getmaxy(win);
    int x = startX + 2;
    int y = win_h - art_count - 2;

    if (y < 1) {
        y = 1;
    }

    for (int i = 0; i < art_count && y + i < win_h - 1; i++) {
        mvwprintw(win, y + i, x, "%ls", art[i]);
    }
}

static void DrawIrrigationAsciiArt(WINDOW* win, int startX) {
    static const wchar_t* art[] = {
        L"⠀⠀⠀⠀⠀⠀⢀⣤⡄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⣦⡀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⢠⡿⠉⢻⡆⠀⠀⠀⠀⢀⡀⠀⠀⠀⠀⣼⠏⠘⣷⡀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⢸⡇⠀⢸⡿⠀⠀⠀⣴⡟⢻⣦⠀⣀⠀⣿⡀⠀⣿⠇⢀⣀⠀⠀⠀",
        L"⠀⠀⢸⣿⠛⠿⣿⣦⣿⠿⠛⠛⠀⣿⠀⠀⣿⠀⠙⠛⢿⣷⣼⡿⠟⠛⣿⠀⠀⠀",
        L"⠀⠀⠀⣿⣆⡀⠘⣿⠏⠀⣶⠶⢶⣿⣆⣰⣿⡶⠶⣶⠀⢹⣿⠁⣀⣼⣏⠀⠀⠀",
        L"⠀⠀⢸⣿⠛⠻⣿⣿⣿⠄⢻⣇⠀⠈⣿⣿⠁⠀⣸⡟⢠⣿⣿⡿⠛⠋⣿⠀⠀⠀",
        L"⠀⠀⢀⣻⣆⡀⠘⣿⠇⠀⣾⠿⢷⣶⣾⣷⣶⡾⠿⣷⠀⢹⣿⠀⣀⣼⣏⠀⠀⠀",
        L"⠀⠀⢸⣿⠛⠻⣿⣿⣿⠀⢻⣇⠀⠈⢿⡿⠁⠀⣸⡟⠠⣿⣿⡿⠛⠉⣿⠀⠀⠀",
        L"⠀⠀⠀⢻⣦⣀⠘⣿⠇⠀⣿⠿⠿⣶⣾⣷⣶⠿⠿⣿⠀⢹⣿⢀⣀⣼⠏⠀⠀⠀",
        L"⠀⠀⠀⠀⠈⠛⠛⣿⠛⠀⢹⣧⠀⠈⢿⡿⠁⠀⣼⡏⠀⢻⡟⠛⠉⠁⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⣿⠀⠀⠀⠙⠻⠶⢾⡷⠶⠟⠋⠀⠀⢸⡇⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⣿⠀⠀⠀⠀⠀⠀⢸⡇⠀⠀⠀⠀⠀⢸⡇⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀"
    };

    int art_count = (int)(sizeof(art) / sizeof(art[0]));
    int win_h = getmaxy(win);
    int x = startX + 2;
    int y = win_h - art_count - 2;

    if (y < 1) {
        y = 1;
    }

    for (int i = 0; i < art_count && y + i < win_h - 1; i++) {
        mvwprintw(win, y + i, x, "%ls", art[i]);
    }
}

static void DrawCommerceAsciiArt(WINDOW* win, int startX) {
    static const wchar_t* art[] = {
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⠶⠖⠛⠛⠋⠉⠙⠛⠛⠒⠶⣄⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⡧⣄⣀⡀⠀⠀⠀⠀⠀⢀⣀⣠⢼⡇⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⢀⣠⡤⠶⠶⠦⢼⣷⣤⣉⣉⣉⡛⠛⢛⣉⣉⣉⣤⢾⡇⠀⠀⠀",
        L"⠀⠀⠀⠀⢀⡴⠋⠁⠀⠀⠀⠀⠀⠈⠻⣎⣉⣉⣉⣉⣉⣉⣉⣡⣤⢾⡇⠀⠀⠀",
        L"⠀⠀⠀⠀⡾⠁⠀⢀⡴⠋⠉⠉⠀⠀⠀⠘⣯⣉⣉⣉⣉⣉⣉⣥⡴⢾⡇⠀⠀⠀",
        L"⠀⠀⠀⢸⡇⠀⠀⣺⣗⣒⣒⡂⠀⠀⠀⠀⢹⣉⣉⣉⣉⣉⣩⣤⡴⢾⡇⠀⠀⠀",
        L"⠀⠀⠀⠈⣇⠀⠀⠙⣯⠉⠉⠁⠀⠀⠀⠀⣿⣉⣉⣉⣉⣉⣡⣤⠴⢾⡇⠀⠀⠀",
        L"⠀⠀⠀⠀⠘⢦⡀⠀⠈⠙⠛⠛⠀⠀⢀⣾⣥⣌⣉⣉⣉⣩⣤⣤⠶⢻⡇⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠈⠙⠶⣤⣄⣀⣤⡤⠞⠿⠦⣤⣤⣍⣉⣉⣤⣤⠤⠶⠋⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀"
    };

    int art_count = (int)(sizeof(art) / sizeof(art[0]));
    int win_h = getmaxy(win);
    int x = startX + 2;
    int y = win_h - art_count - 2;

    if (y < 1) {
        y = 1;
    }

    for (int i = 0; i < art_count && y + i < win_h - 1; i++) {
        mvwprintw(win, y + i, x, "%ls", art[i]);
    }
}

static void DrawEquitationAsciiArt(WINDOW* win, int startX) {
    static const wchar_t* art[] = {
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⡴⢶⡿⠂⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⠞⣩⡶⠛⠛⢦⡀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⡾⢃⣼⠋⠀⣈⠛⠉⠻⣆⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠀⠀⣠⣤⣤⣤⣤⣤⣤⣤⣿⠴⠞⠁⠀⠀⡿⠛⢶⣄⣼⠃⠀⠀⠀",
        L"⠀⠀⠀⢀⡾⢋⣽⠋⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣧⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⢸⡇⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⡏⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⢸⣧⡏⣿⠀⠀⠀⢠⣗⡀⠀⠀⠀⠀⣾⠀⢰⡟⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠈⠉⠀⣿⠀⠀⣠⠟⠉⠙⠛⠛⠛⠛⢻⡀⢸⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⢸⡇⢠⡞⠁⠀⠀⠀⠀⠀⠀⠀⢸⡇⢸⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⢸⡷⠾⢧⡀⠀⠀⠀⠀⠀⠀⠀⢸⡷⠾⢧⡄⠀⠀⠀⠀⠀⠀⠀⠀",
        L"⠀⠀⠀⠀⠀⠘⠛⠛⠛⠃⠀⠀⠀⠀⠀⠀⠀⠘⠛⠛⠛⠃⠀⠀⠀⠀⠀⠀⠀⠀"
    };

    int art_count = (int)(sizeof(art) / sizeof(art[0]));
    int win_h = getmaxy(win);
    int x = startX + 2;
    int y = win_h - art_count - 2;

    if (y < 1) {
        y = 1;
    }

    for (int i = 0; i < art_count && y + i < win_h - 1; i++) {
        mvwprintw(win, y + i, x, "%ls", art[i]);
    }
}



void DrawTechInfoInSameWin(WINDOW *win, TechNode* selected, int startX, Game* game) { // Dessine les informations détaillées d'une technologie sélectionnée dans la même fenêtre que l'arbre technologique, à une position fixe à droite de la partie réservée à l'affichage de l'arbre.
    if (!selected) return;
    wattrset(tech_tree, A_NORMAL);
    int x = startX + 2;
    int y = 2;
    int win_h = getmaxy(win);
    int win_w = getmaxx(win);
    int text_width = win_w - x - 2;
    if (text_width < 15) text_width = 15;

    mvwprintw(win, y++, x, "Nom: %s", selected->tech->name);
    mvwprintw(win, y++, x, "Cout: %d", selected->tech->cost);

    y++;
    mvwprintw(win, y++, x, "Description:");

    // Wrap description text
    const char* desc = selected->tech->description;
    int desc_len = strlen(desc);
    int desc_idx = 0;
    while (desc_idx < desc_len && y < win_h - 6) {
        int to_print = text_width;
        if (desc_idx + to_print > desc_len) {
            to_print = desc_len - desc_idx;
        }
        mvwprintw(win, y++, x, "%.*s", to_print, desc + desc_idx);
        desc_idx += to_print;
    }

    y++;

    if (selected->tech->status == 0)
        mvwprintw(win, y, x, "Statut: Debloquee");
    else if (selected->tech->status == 1)
        mvwprintw(win, y, x, "Statut: Disponible");
    else {
        mvwprintw(win, y, x, "Statut: Indisponible");   
        if (y + 1 < win_h - 3) {
            mvwprintw(win, y + 1, x, "Debloquez les");
            mvwprintw(win, y + 2, x, "pre-requis");
        }
        wattrset(tech_tree, A_NORMAL);
    }

    if (game != NULL && current_tech == selected->tech) {
        int bar_y = y + 3;
        int bar_w = getmaxx(win) - x - 4;
        int cost = selected->tech->cost;
        int progress = game->science_totale;

        if (bar_w < 10) bar_w = 10;
        if (cost < 1) cost = 1;
        if (progress < 0) progress = 0;
        if (progress > cost) progress = cost;

        mvwprintw(win, bar_y, x, "Recherche en cours");
        for (int i = 0; i < bar_w; i++) {
            int filled = (progress * bar_w) / cost;
            if (i < filled) {
                wattron(win, COLOR_PAIR(TECH_PAIR_CURRENT) | A_BOLD);
                mvwaddch(win, bar_y + 1, x + i, ACS_CKBOARD);
                wattroff(win, COLOR_PAIR(TECH_PAIR_CURRENT) | A_BOLD);
            } else {
                wattron(win, A_DIM);
                mvwaddch(win, bar_y + 1, x + i, ACS_CKBOARD);
                wattroff(win, A_DIM);
            }
        }
        mvwprintw(win, bar_y + 2, x, "%d/%d science", progress, selected->tech->cost);
    }

    if (selected->tech->name != NULL && strcmp(selected->tech->name, "Chasse") == 0) {
        DrawHuntAsciiArt(win, startX);
    }

    if (selected->tech->name != NULL && strcmp(selected->tech->name, "Ecriture") == 0) {
        DrawWritingAsciiArt(win, startX);
    }

    if (selected->tech->name != NULL && strcmp(selected->tech->name, "Artisanat") == 0) {
        DrawCraftAsciiArt(win, startX);
    }

    if (selected->tech->name != NULL && strcmp(selected->tech->name, "Maconnerie") == 0) {
        DrawMasonryAsciiArt(win, startX);
    }

    if (selected->tech->name != NULL && strcmp(selected->tech->name, "Agriculture") == 0) {
        DrawAgricultureAsciiArt(win, startX);
    }

    if (selected->tech->name != NULL && strcmp(selected->tech->name, "Irrigation") == 0) {
        DrawIrrigationAsciiArt(win, startX);
    }

    if (selected->tech->name != NULL && strcmp(selected->tech->name, "Commerce") == 0) {
        DrawCommerceAsciiArt(win, startX);
    }

    if (selected->tech->name != NULL && strcmp(selected->tech->name, "Equitation") == 0) {
        DrawEquitationAsciiArt(win, startX);
    }
}



void highlightCurrentBox(TechNode* node, int camX, int camY) {
    if (!node || TechIsRootNode(node)) return;

    int win_h = getmaxy(tech_tree);
    int win_w = getmaxx(tech_tree);
    int split = win_w - TECH_TREE_INFO_WIDTH;
    if (split < TECH_BOX_W + 4) {
        split = win_w / 2;
    }
    if (split < TECH_BOX_W + 4) {
        split = TECH_BOX_W + 4;
    }

    int x = node->depth * TECH_SPACING_X - camX + TECH_TREE_MARGIN_X;
    int y = node->posY * TECH_SPACING_Y - camY + TECH_TREE_MARGIN_Y;

    if (x < TECH_TREE_MARGIN_X || x + TECH_BOX_W >= split ||
        y < TECH_TREE_MARGIN_Y || y + TECH_BOX_H >= win_h - 1) {
        return;
    }

    wattrset(tech_tree, A_REVERSE);

    for (int i = 1; i < TECH_BOX_H - 1; i++) {
        for (int j = 1; j < TECH_BOX_W - 1; j++) {
            mvwaddch(tech_tree, y + i, x + j, ' ');
        }
    }

    
    int len = (int)strlen(node->tech->name);
    int tx = x + (TECH_BOX_W - len) / 2;
    mvwprintw(tech_tree, y + 2, tx, "%s", node->tech->name);

    wattrset(tech_tree, A_NORMAL);
}

void DrawTechTree(int camX, int camY, Game* game, Tech* current) {
    werase(tech_tree);
    box(tech_tree, 0, 0);

    int width = getmaxx(tech_tree);
    int split = width - TECH_TREE_INFO_WIDTH;
    if (split < TECH_BOX_W + 4) {
        split = width / 2;
    }
    if (split < TECH_BOX_W + 4) {
        split = TECH_BOX_W + 4;
    }

   
    for (int y = 1; y < getmaxy(tech_tree) - 1; y++) { //separation 
        mvwaddch(tech_tree, y, split, ACS_VLINE);
    }

    
        TechNode *cur = FindNode(current);

        for (int i = 0; i < NodeCount; i++) { //les liens first
            DrawTechLink(tech_tree, &nodes[i], camX, camY);
        }

    
    for (int i = 0; i < NodeCount; i++) { //les boxs
        TechNode *n = &nodes[i];
        if (TechIsRootNode(n)) {
            continue;
        }

        int x = n->depth * TECH_SPACING_X - camX + TECH_TREE_MARGIN_X;
        int y = n->posY * TECH_SPACING_Y - camY + TECH_TREE_MARGIN_Y;

        if (x >= TECH_TREE_MARGIN_X && x + TECH_BOX_W < split &&
            y >= TECH_TREE_MARGIN_Y && y + TECH_BOX_H < getmaxy(tech_tree) - 1) {
            DrawTechBox(tech_tree, n, x, y, (n == cur));
        }
    }

    highlightCurrentBox(cur, camX, camY); /// Met en surbrillance la technologie actuellement sélectionnée
    DrawTechInfoInSameWin(tech_tree, cur, split, game); // Affiche les informations détaillées de la technologie sélectionnée dans la partie droite de la fenêtre
}

int ConfirmMenu(WINDOW* win, const char* message) {
    // Calculer la largeur maximale (70% de la fenêtre parente)
    int max_width = (getmaxx(win) * 7) / 10;
    if (max_width < 30) max_width = 30;
    if (max_width > 100) max_width = 100;
    
    // Wrapper le message sur plusieurs lignes si nécessaire
    const char* options_line = "O: confirmer | N: annuler";
    int options_len = strlen(options_line);
    int content_width = max_width - 4; // 2 caractères de marge de chaque côté
    
    if (content_width < 20) content_width = 20;
    
    // Compter le nombre de lignes nécessaires pour le message
    int msg_len = strlen(message);
    int lines = (msg_len + content_width - 1) / content_width;
    if (lines < 1) lines = 1;
    
    // Déterminer les dimensions finales
    int width = content_width + 4; // +2 pour marges +2 pour bordures
    if (options_len + 4 > width) {
        width = options_len + 4;
    }
    
    int height = lines + 4; // +1 pour ligne vide +1 pour options +2 pour bordures
    
    int startX = (getmaxx(win) - width) / 2;
    int startY = (getmaxy(win) - height) / 2;
    
    if (startX < 0) startX = 0;
    if (startY < 0) startY = 0;

    WINDOW* confirmWin = newwin(height, width, startY, startX);
    box(confirmWin, 0, 0);

    // Afficher le message avec wrapping
    int y = 1;
    int msg_idx = 0;
    while (msg_idx < msg_len && y < height - 2) {
        int to_print = content_width;
        if (msg_idx + to_print > msg_len) {
            to_print = msg_len - msg_idx;
        }
        mvwprintw(confirmWin, y, 2, "%.*s", to_print, message + msg_idx);
        msg_idx += to_print;
        y++;
    }
    
    // Afficher les options
    mvwprintw(confirmWin, height - 2, 2, "%s", options_line);

    wrefresh(confirmWin);

    int ch = wgetch(confirmWin); // Utiliser qu'un seul wgetch

    delwin(confirmWin);

    if (ch == 'O' || ch == 'o') {
        return 1;
    }
    return 0;
}


static void DrawUnitAsciiArt(WINDOW* win, int start_y, int start_x, int unit_type) {
    (void)start_x;
    static const char* colon_art[] = {
        "=======*+==============++++============",
        "+======+*#%%%#%%%#+==========----======",
        "========+*%%##*%%#*#%@@*#@%*++=--------",
        "--------+=*%%%%######*#%@@@@%=----=====",
        "--------===%@%%%*%**##%@@%%%#=-====-==+",
        "---------+=#%@%%*==+**#%%@@%%#=---==+**",
        "---------==#%#=+%#+=+#%*=#%%%#------+**",
        "----------+%%%###**#%%%%%#*+*#+----=+**",
        "-:----::::++--------:----:::::-=+++++**",
        "-::::::-::==:::::::::::::::::-=+++*****",
        "-:::::---:-*-::::::::::-----=++++++++++",
        "=--::::::::+#-:::=##+-:-----====+======",
        "=+=-:::::::-*#+-:+@@#-:::::::---:::--==",
        "===--:::::::+:+*++*#-::::::::::::::--==",
        "=++====--:::=-:-*####*-::::::::::::::::",
        "+++==---:::::+::+#####+:....:::......:.",
        "++=====---:::+::=####=++:.............."
    };
    static const char* warrior_art[] = {
"...........;:;............",
"...........;:::;..........",
"..........;;.;::::........",
"........;;;;;;.;::::......",
"........;++;;;x.:;;:;;:;..",
".......;;x++++;...:;;+x;..",
"..;;;;;;;+++xx+;;:;;+x+;+;",
";;xxx;;+;xx+++;++;;;;xXx:;",
"x;;;;;:.;;x;;;+;;;+++;;...",
";;:.:;+.;+;;;;;..;x;;.....",
".;;;.:+;;+x;++++..........",
"..;+;:++;;;;;;;++.........",
"...;;++;+++;;+;;+.........",
"......;;;+x.;+;;;;........",
"......+;;;:..;;;+.........",
"......;;;+...;+;;.........",
"......x+;;...:;++:........",
"....;;;+;.....;+;;;......."

    };

    const char** art = (unit_type == 0) ? colon_art : warrior_art;
    int lines = (unit_type == 0) ? (int)(sizeof(colon_art)/sizeof(colon_art[0])) : (int)(sizeof(warrior_art)/sizeof(warrior_art[0]));
    int width = 0;

    for (int i = 0; i < lines; i++) {
        int len = (int)strlen(art[i]);
        if (len > width) width = len;
    }

    int winw = getmaxx(win);
    int x0 = (winw - width) / 2;
    if (x0 < 1) x0 = 1;

    for (int i = 0; i < lines; i++) {
        int line_len = (int)strlen(art[i]);
        int x = x0 + (width - line_len) / 2;
        if (x < 1) x = 1;
        mvwprintw(win, start_y + i, x, "%s", art[i]);
    }
}





void DrawUnitCreationMenu() {
    if (createunit_win == NULL) return;

    werase(createunit_win);
    box(createunit_win, 0, 0);

    int w = getmaxx(createunit_win);
    mvwprintw(createunit_win, 1, (w - (int)strlen("Creation d'unite")) / 2, "%s", "Creation d'unite");

    int preview_type = UnitCreationMenuSelection;
    const char* unit_name = (preview_type == COLON) ? "Colon" : "Guerrier";
    int unit_cost = unit_table[preview_type].cost;
    char info_line[128];
    snprintf(info_line, sizeof(info_line), "%s  |  Cout: %d prod", unit_name, unit_cost);
    /* réduire l'espace: afficher l'info juste sous le titre */
    mvwprintw(createunit_win, 2, (w - (int)strlen(info_line)) / 2, "%s", info_line);

    /* démarrer l'ASCII art un cran plus haut pour gagner de l'espace */
    DrawUnitAsciiArt(createunit_win, 4, 0, preview_type);

    int button_y = getmaxy(createunit_win) - 3;
    int confirm_x = w / 2 - 18;
    int cancel_x = w / 2 + 6;

    if (CreateUnitConfirmSelection == 0) wattron(createunit_win, A_REVERSE);
    mvwprintw(createunit_win, button_y, confirm_x, "Confirmer");
    wattroff(createunit_win, A_REVERSE);

    if (CreateUnitConfirmSelection == 1) wattron(createunit_win, A_REVERSE);
    mvwprintw(createunit_win, button_y, cancel_x, "Annuler");
    wattroff(createunit_win, A_REVERSE);
}





void DrawBuildingMenu() {
    if (createunit_win == NULL) return;

    werase(createunit_win);
    box(createunit_win, 0, 0);

    int w = getmaxx(createunit_win);
    int h = getmaxy(createunit_win);
    
    mvwprintw(createunit_win, 1, (w - (int)strlen("Construction de batiment")) / 2, "%s", "Construction de batiment");

    int buildings[6] = {BUILDING_CASERNE, BUILDING_GRENIER, BUILDING_ATELIER, BUILDING_BIBLI, BUILDING_MARCHE, BUILDING_MURAILLE};
    int start_y = 3;
    int item_height = 2;

    for (int i = 0; i < 6; i++) {
        BuildingDef *b = &building_table[buildings[i]];
        int y = start_y + (i * item_height);

        if (BuildingMenuSelection == i) {
            wattron(createunit_win, A_REVERSE);
        }
        
        char building_info[128];
        snprintf(building_info, sizeof(building_info), "%s (Cout: %d prod | Entretien: %d)", b->name, b->cost, b->entretien);
        mvwprintw(createunit_win, y, (w - (int)strlen(building_info)) / 2, "%s", building_info);
        
        if (BuildingMenuSelection == i) {
            wattroff(createunit_win, A_REVERSE);
        }
    }

    int button_y = h - 3;
    int confirm_x = w / 2 - 18;
    int cancel_x = w / 2 + 6;

    if (BuildingConfirmSelection == 0) wattron(createunit_win, A_REVERSE);
    mvwprintw(createunit_win, button_y, confirm_x, "Confirmer");
    wattroff(createunit_win, A_REVERSE);

    if (BuildingConfirmSelection == 1) wattron(createunit_win, A_REVERSE);
    mvwprintw(createunit_win, button_y, cancel_x, "Annuler");
    wattroff(createunit_win, A_REVERSE);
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
