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

/** @brief Renvoie le nom affiché d'un type d'unité */
const char* unit_type_name(UnitType type);

void free_unit(Unit *unit, Map* map, Game* game);
int entretient_units(Game* game);

/**
 * @brief Convertit un type d'unité en entier pour faciliter la sauvegarde et le chargement des unités dans le jeu
 * @param type Le type d'unité à convertir
 * @return Un entier représentant le type d'unité, ou -1 si le type est inconnu
 * @author Louis Bernamont
 */
int type_to_int(UnitType type);

/** @brief Renvoie la liste des unités alliées dans le jeu
 *  @param game Le jeu à analyser
 *  @return La liste des unités alliées
 *  @author Louis Bernamont
 */
List* unit_ally_list(Game* game);
#endif
