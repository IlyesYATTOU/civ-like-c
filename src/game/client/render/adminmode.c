#include <ncurses.h>
#include "adminmode.h"
#include "../../game.h"
#include "../../unit.h"
#include <string.h>
#include "camera.h"

static int admin_mode_enabled = 0;

/** 
 * @brief Vérifie si le mode administrateur est activé
 * @return 1 si le mode administrateur est activé, 0 sinon
 */
int AdminModeIsEnabled(void) {
	return admin_mode_enabled;
}

/** 
 * @brief Bascule l'état du mode administrateur
 */
void AdminModeToggle(void) {
	admin_mode_enabled = !admin_mode_enabled;
}

/** 
 * @brief Définit explicitement l'état du mode administrateur
 * @param enabled 1 pour activer le mode administrateur, 0 pour le désactiver
 */
void AdminModeSet(int enabled) {
	admin_mode_enabled = enabled ? 1 : 0;
}

/** 
 * @brief Donne de la science au joueur
 * @param game Pointeur vers la structure de jeu
 * @param amount Quantité de science à ajouter
 */
void AdminModeGiveScience(Game* game, int amount) {
	if (game == NULL) return;
	game->science_totale += amount;
	if (game->science_totale < 0) game->science_totale = 0;
}

/** 
 * @brief Donne de l'or au joueur
 * @param game Pointeur vers la structure de jeu
 * @param amount Quantité d'or à ajouter
 */
void AdminModeGiveGold(Game* game, int amount) {
	if (game == NULL) return;
	game->or_total += amount;
	if (game->or_total < 0) game->or_total = 0;
}


static const char* terrain_name(Terrain t) {
	switch (t) {
		case Plaine: return "Plaine";
		case Foret: return "Foret";
		case Montagne: return "Montagne";
		case Eau: return "Eau";
		case Desert: return "Desert";
		case Toundra: return "Toundra";
		default: return "Inconnu";
	}
}

static const char* ressource_name(Ressource r) {
	switch (r) {
		case Aucune: return "Aucune";
		case Ble: return "Ble";
		case Fer: return "Fer";
		case Epices: return "Epices";
		case Specimens: return "Specimens";
		case Chevaux: return "Chevaux";
		default: return "Inconnue";
	}
}

static const char* projet_name(Projet_type p) {
	switch (p) {
		case Projet_Grenier: return "Grenier";
		case Projet_Atelier: return "Atelier";
		case Projet_Biblioteque: return "Bibliotheque";
		case Projet_Marche: return "Marche";
		case Projet_Caserne: return "Caserne";
		case Projet_Muraille: return "Muraille";
		case Projet_Colon: return "Colon";
		case Projet_Guerrier: return "Guerrier";
		default: return "Inconnu";
	}
}

/** 
 * @brief Affiche une fenêtre d'inspection pour une case donnée, montrant les détails du terrain, des ressources, de l'unité et de la ville présentes
 * @param map Pointeur vers la carte du jeu
 * @param game Pointeur vers la structure de jeu
 * @param x Coordonnée x de la case à inspecter
 * @param y Coordonnée y de la case à inspecter
 */
void AdminModeInspectTile(Map* map, Game* game, int x, int y) {
	if (!admin_mode_enabled || map == NULL || game == NULL) return;
	if (x < 0 || x >= MapRuntimeLargeur || y < 0 || y >= MapRuntimeHauteur) return;

	int win_h = 20;
	int win_w = 72;
	if (win_h > LINES - 2) win_h = LINES - 2;
	if (win_w > COLS - 2) win_w = COLS - 2;
	if (win_h < 10 || win_w < 40) return;

	int start_y = (LINES - win_h) / 2;
	int start_x = (COLS - win_w) / 2;
	WINDOW* info = newwin(win_h, win_w, start_y, start_x);
	if (info == NULL) return;

	const Case* c = &map->cases[y][x];
	int line = 1;

	werase(info);
	box(info, 0, 0);

	mvwprintw(info, line++, 2, "ADMIN INSPECT - Case (%d,%d)", x, y);
	mvwprintw(info, line++, 2, "Terrain: %s", terrain_name(c->TypeDeTerrain));
	mvwprintw(info, line++, 2, "Ressource: %s", ressource_name(c->Ressources));
	mvwprintw(info, line++, 2, "Occupee: unite=%s | ville=%s | camp=%s", c->unit ? "oui" : "non", c->ville ? "oui" : "non", c->camp ? "oui" : "non");

	line++;
	mvwprintw(info, line++, 2, "Unite:");
	if (c->unit) {
		Unit* u = c->unit;
		mvwprintw(info, line++, 4, "Nom=%s | Type=%s | ID=%d", u->name, (u->type == COLON ? "Colon" : "Guerrier"), u->id);
		mvwprintw(info, line++, 4, "HP=%d | ATK=%d | DEF=%d | PM=%d/%d | Ally=%d", u->hp, u->attack, u->defense, u->pm, u->pm_max, u->ally);
	} else {
		mvwprintw(info, line++, 4, "Aucune unite");
	}

	line++;
	mvwprintw(info, line++, 2, "Ville:");
	if (c->ville) {
		Ville* v = c->ville;
		mvwprintw(info, line++, 4, "ID=%d | Pos=(%d,%d) | Pop=%d | Taille=%d", v->id, v->x, v->y, v->population, v->size);
		mvwprintw(info, line++, 4, "HP=%d | DEF=%d | Food=%d | Prod=%d | Sci=%d | Or=%d", v->hp, v->defense, v->food_tour, v->production_tour, v->science_tour, v->or_tour);
		mvwprintw(info, line++, 4, "FoodTotal=%d | Production=%d | Entretien=%d", v->food_total, v->production, v->entretien);

		if (v->projet) {
			mvwprintw(info, line++, 4, "Projet=%s | Cout=%d | Entretien=%d", projet_name(v->projet->type), v->projet->cout, v->projet->entretien);
			int progress = v->production;
			int percent = (v->projet->cout > 0) ? (progress * 100) / v->projet->cout : 0;
			if (percent < 0) percent = 0;
			if (percent > 100) percent = 100;
			mvwprintw(info, line++, 4, "Projet progress=%d%% (%d/%d)", percent, progress, v->projet->cout);
		} else {
			mvwprintw(info, line++, 4, "Aucun projet");
		}
	} else {
		mvwprintw(info, line++, 4, "Aucune ville");
	}

	mvwprintw(info, win_h - 2, 2, "Appuie sur une touche pour fermer");
	wrefresh(info);
	wgetch(info);
	delwin(info);
}



/** 
 * @brief Ouvre un menu de téléportation pour entrer les coordonnées de destination
 * @param map Pointeur vers la carte du jeu
 * @param CurseurX Pointeur vers la coordonnée x du curseur
 * @param CurseurY Pointeur vers la coordonnée y du curseur
 */
void AdminModeTeleport(Map* map, int* CurseurX, int* CurseurY) {
    if (!admin_mode_enabled || map == NULL || CurseurX == NULL || CurseurY == NULL) return;

    int win_h = 10;
    int win_w = 60;
    if (win_h > LINES - 2) win_h = LINES - 2;
    if (win_w > COLS - 2) win_w = COLS - 2;
    if (win_h < 8 || win_w < 40) return;

    int start_y = (LINES - win_h) / 2;
    int start_x = (COLS - win_w) / 2;
    WINDOW* tp_win = newwin(win_h, win_w, start_y, start_x);
    if (tp_win == NULL) return;

    werase(tp_win);
    box(tp_win, 0, 0);

    mvwprintw(tp_win, 1, 2, "ADMIN TELEPORT");
    mvwprintw(tp_win, 2, 2, "Position actuelle: (%d, %d)", *CurseurX, *CurseurY);
    mvwprintw(tp_win, 4, 2, "Entrez les coordonnees de destination:");

    echo();
    curs_set(1);

    int new_x = 0, new_y = 0;
	mvwprintw(tp_win, 5, 2, "X (0-%d): ", MapRuntimeLargeur - 1);
    wrefresh(tp_win);
    wscanw(tp_win, "%d", &new_x);

	mvwprintw(tp_win, 6, 2, "Y (0-%d): ", MapRuntimeHauteur - 1);
    wrefresh(tp_win);
    wscanw(tp_win, "%d", &new_y);

    noecho();
    curs_set(0);

	if (new_x >= 0 && new_x < MapRuntimeLargeur && new_y >= 0 && new_y < MapRuntimeHauteur) {
        Unit* unit = map->cases[*CurseurY][*CurseurX].unit;
        if (unit != NULL) {
            map->cases[*CurseurY][*CurseurX].unit = NULL;
            unit->x = new_x;
            unit->y = new_y;
            map->cases[new_y][new_x].unit = unit;
        }
        *CurseurX = new_x;
        *CurseurY = new_y;
        CameraCenter(new_x, new_y);
        mvwprintw(tp_win, win_h - 2, 2, "Teleportation OK!");
    } else {
        mvwprintw(tp_win, win_h - 2, 2, "Coordonnees invalides!");
    }
    wrefresh(tp_win);
    wgetch(tp_win);
    delwin(tp_win);
}