#ifndef UNIT_H
#define UNIT_H

#include "technologies.h"
#include "map.h"
#include "game.h"

typedef struct { 
    int cost;
    int entretien;
    int pv;
    int atk;
    int def;
    int pm;     // initial movement points
    int pm_max; // maximum movement points
    Tech *prerequis;
} UnitDef;

extern UnitDef unit_table[NB_UNIT_TYPES];
int unit_create(UnitType type, int x, int y,  Map* map, Game* game);
void unit_create_enemy(UnitType type, int x, int y,  Map* map, Game* game);
void free_unit(Unit *unit, Map* map, Game* game);
int entretient_units(Game* game);

/**
 * @brief Convertit un type d'unité en entier pour faciliter la sauvegarde et le chargement des unités dans le jeu
 * @param type Le type d'unité à convertir
 * @return Un entier représentant le type d'unité, ou -1 si le type est inconnu
 * @author Louis Bernamont
 */
int type_to_int(UnitType type);

/**
 * @brief Convertit un entier en type d'unité pour recréer les unités à partir de la sauvegarde du jeu
 * @param value L'entier à convertir
 * @return Le type d'unité correspondant à l'entier, ou -1 si l'entier ne correspond à aucun type d'unité connu
 * @author Louis Bernamont
 */
int int_to_type(int value);

/** @brief Vérifie s'il n'y a aucun colon dans les unités du jeu
 *  @param game Le jeu à vérifier
 *  @return 1 s'il n'y a aucun colon, 0 s'il y a au moins un colon
 *  @author Louis Bernamont
 */
int no_colon(Game* game);

/** @brief Compte le nombre d'unités alliées dans le jeu
 *  @param game Le jeu à analyser
 *  @return Le nombre d'unités alliées
 *  @author Louis Bernamont
 */
int unit_amount_of_allies(Game* game);

/** @brief Renvoie la liste des unités alliées dans le jeu
 *  @param game Le jeu à analyser
 *  @return La liste des unités alliées
 *  @author Louis Bernamont
 */
List* unit_ally_list(Game* game);
#endif