#include "unit.h"
#include "game.h"
#include "map.h"
#include <stdio.h>
#include <stdlib.h>

UnitDef unit_table[NB_UNIT_TYPES] = {
    [COLON] = {50,0,50,0,10,1,2,NULL},
    [GUERRIER] = {40,1,40,15,3,2,3,NULL},
};

const char* unit_type_name(UnitType type) {
    return type == COLON ? "Colon" : "Guerrier";
}

static int max_unit_id(Game* game) {
    int max_id = 0;
    for (List* l = game->units; l != NULL; l = l->next) {
        Unit* unit = *(Unit**)l->data;
        if (unit->id > max_id) max_id = unit->id;
    }
    return max_id;
}


int unit_create(UnitType type, int x, int y,  Map* map, Game* game) {
    /* Validate parameters before allocating to avoid leaks when callers pass NULL */
    if (map == NULL || game == NULL || x >= map->largeur || y >= map->hauteur || x < 0 || y < 0) return 0;
    if (type < 0 || type >= NB_UNIT_TYPES) {
        return 0;
    }
    if (map->cases[y][x].unit != NULL) {
        return 0; // La case est déjà occupée
    }
    Unit *unit = malloc(sizeof(Unit));
    if (unit == NULL) return 0;

    unit->type = type;
    snprintf(unit->name, sizeof(unit->name), "%s", unit_type_name(type));

    unit->hp = unit_table[type].pv;
    unit->attack = unit_table[type].atk;
    unit->defense = unit_table[type].def;
    unit->pm = unit_table[type].pm+ is_unlocked(equitation);
    unit->pm_max = unit_table[type].pm_max + is_unlocked(equitation);

    unit->x = x;
    unit->y = y;
    unit->id = max_unit_id(game) + 1;
    unit->ally = 1;

    map->cases[y][x].unit = unit;
    game->units = create_list(game->units, &unit, sizeof(Unit*));
    return 1;
}

void free_unit(Unit *unit, Map* map, Game* game) {
    if (unit == NULL || game == NULL) return;
    if (map != NULL) {
        int mh = map_effective_height(map);
        int mw = map_effective_width(map);
        if (unit->y >= 0 && unit->y < mh && unit->x >= 0 && unit->x < mw) {
            map->cases[unit->y][unit->x].unit = NULL;
        }
    }
    game->units = remove_from_list(game->units, &unit, sizeof(Unit*));
    free(unit);
}

int entretient_units(Game* game) {
    int total_entretien = 0;
    for (List* l = game->units; l != NULL; l = l->next) {
        Unit* unit = *(Unit**)l->data;
        if (unit->ally == 1) {
            total_entretien += unit_table[unit->type].entretien;
        }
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

List* unit_ally_list(Game* game) {
    List* allies = NULL;
    for (List* l = game->units; l != NULL; l = l->next) {
        Unit* unit = *(Unit**)l->data;
        if (unit->ally == 1) {
            allies = create_list(allies, &unit, sizeof(Unit*));
        }
    }
    return allies;
}
