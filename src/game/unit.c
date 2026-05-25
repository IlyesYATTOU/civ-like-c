#include "unit.h"
#include "game.h"
#include "map.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

UnitDef unit_table[NB_UNIT_TYPES] = {
    [COLON] = {50,0,50,0,10,1,2,NULL},
    [GUERRIER] = {40,1,40,15,3,2,3,NULL},
};

int max_unit_id(Game* game) {
    int max_id = 0;
    for (List* l = game->units; l != NULL; l = l->next) {
        Unit* unit = *(Unit**)l->data;
        if (unit->id > max_id) max_id = unit->id;
    }
    return max_id;
}


int unit_create(UnitType type, int x, int y,  Map* map, Game* game) {
    Unit *unit = malloc(sizeof(Unit));
    if (unit == NULL  || map == NULL || game == NULL) return 0;
    if (type < 0 || type >= NB_UNIT_TYPES) {
        free(unit);
        return 0;
    }

    if (map->cases[y][x].unit != NULL) {
        free(unit);
        return 0; // La case est déjà occupée
    }

    switch (type) {
        case COLON: unit->type = COLON; break;
        case GUERRIER: unit->type = GUERRIER; break;
        default: unit->type = COLON; break;
    }

    snprintf(unit->name, sizeof(unit->name), "%s", type == COLON ? "Colon" : "Guerrier");

    unit->hp = unit_table[type].pv;
    unit->attack = unit_table[type].atk;
    unit->defense = unit_table[type].def;
    unit->pm = unit_table[type].pm;
    unit->pm_max = unit_table[type].pm_max;

    unit->x = x;
    unit->y = y;
    unit->id = max_unit_id(game) + 1;
    unit->ally = 1;

    map->cases[y][x].unit = unit;
    game->units = create_list(game->units, &unit, sizeof(Unit*));
    return 1;
}

void unit_create_enemy(UnitType type, int x, int y,  Map* map, Game* game) {
    if (unit_create(type, x, y, map, game)) {
        Unit* unit = map->cases[y][x].unit;
        if (unit != NULL) {
            unit->ally = 0; // Marque cette unité comme ennemie
        }
    }
}


void free_unit(Unit *unit, Map* map, Game* game) {
    if (unit == NULL || map == NULL || game == NULL) return;
    map->cases[unit->y][unit->x].unit = NULL;
    game->units = remove_from_list(game->units, &unit, sizeof(Unit*));
    free(unit);
}

int entretient_units(Game* game) {
    int total_entretien = 0;
    for (List* l = game->units; l != NULL; l = l->next) {
        Unit* unit = *(Unit**)l->data;
        total_entretien += unit_table[unit->type].entretien;
    }
    return total_entretien;
}

int type_to_int(UnitType type) {
    switch (type) {
        case COLON: return 0;
        case GUERRIER: return 1;
        default: return -1; // Type inconnu
    }
}

int int_to_type(int value) {
    switch (value) {
    case 0:
        return COLON;
    case 1:
        return GUERRIER;
    default:
        return -1; // Valeur inconnue
    }
}

int no_colon(Game* game) {
    for (List* l = game->units; l != NULL; l = l->next) {
        Unit* unit = *(Unit**)l->data;
        if (unit->type == COLON) {
            return 0; // Il y a au moins un colon
        }
    }
    return 1; // Il n'y a aucun colon
}
