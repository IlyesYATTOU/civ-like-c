#ifndef UNIT_H
#define UNIT_H

#include "technologies.h"
#include "map.h"
#include "game.h"

typedef enum {
    UNIT_COLON,
    UNIT_GUERRIER,
    UNIT_COUNT
} UnitType;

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

extern UnitDef unit_table[UNIT_COUNT];
int unit_create(UnitType type, int x, int y,  Map* map, Game* game);
void free_unit(Unit *unit, Map* map, Game* game);
int entretient_units(Game* game);

#endif