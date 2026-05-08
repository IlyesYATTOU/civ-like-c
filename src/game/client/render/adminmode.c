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
	if (x < 0 || x >= Largeur || y < 0 || y >= Hauteur) return;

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
	mvwprintw(info, line++, 2, "Occupee: unite=%s | ville=%s", c->unit ? "oui" : "non", c->ville ? "oui" : "non");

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
 * @brief Téléporte la caméra vers une position donnée
 * @param x Coordonnée x de la position de téléportation
 * @param y Coordonnée y de la position de téléportation
 */
void AdminModeTeleport(Map* map, Game* game, int x, int y) {
    if (!admin_mode_enabled) return;
    if (x < 0 || x >= Largeur || y < 0 || y >= Hauteur) return;

    CameraCenter(x, y);
    
}