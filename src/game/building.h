#ifndef BUILDING_H
#define BUILDING_H

#include "technologies.h"

typedef enum {
    BUILDING_GRENIER,
    BUILDING_ATELIER,
    BUILDING_BIBLI,
    BUILDING_MARCHE,
    BUILDING_CASERNE,
    BUILDING_MURAILLE,
    BUILDING_COUNT
} BuildingType;

typedef struct {
    char *name;
    int cost;
    int entretien;
    int bonus_science;
    int bonus_or;
    int bonus_pv;
    int bonus_food;
    float bonus_croissance;
    int bonus_production;
    int train_military;
    Tech *prerequis;
} BuildingDef;

extern BuildingDef building_table[BUILDING_COUNT];

#endif
