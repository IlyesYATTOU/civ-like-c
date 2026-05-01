#include "unit.h"
#include "game.h"
#include "map.h"
#include <string.h>
#include <stdlib.h>

UnitDef unit_table[UNIT_COUNT] = {
    [UNIT_COLON] = {50,0,10,0,1,2,NULL},
    [UNIT_GUERRIER] = {40,1,15,3,2,3,NULL},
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
    if (unit == NULL ) return 0;
    if (type < 0 || type >= UNIT_COUNT) {
        free(unit);
        return 0;
    }

    switch (type) {
        case UNIT_COLON: unit->type = Colon; break;
        case UNIT_GUERRIER: unit->type = Guerrier; break;
        default: unit->type = Colon; break;
    }

    unit->hp = unit_table[type].pv;
    unit->attack = unit_table[type].atk;
    unit->defense = unit_table[type].def;
    unit->pm = unit_table[type].pm;
    unit->pm_max = unit_table[type].pm;

    unit->x = x;
    unit->y = y;
    unit->id = max_unit_id(game) + 1;
    unit->ally = 1;

    map->cases[y][x].unit = unit;
    return 1;
}

void free_unit(Unit *unit, Map* map, Game* game) {
    map->cases[unit->y][unit->x].unit = NULL;
    remove_from_list(game->units, unit, sizeof(Unit*));
    free(unit);
}

