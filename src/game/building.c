#include "building.h"
#include "technologies.h"
#include <stdio.h>

extern Tech *tech_ecriture;
extern Tech *tech_commerce;
extern Tech *tech_maconnerie;

BuildingDef building_table[BUILDING_COUNT] = {
    [BUILDING_GRENIER] = {"Grenier",30,1,0,0,0,3,1.5,0,-1,0,NULL},
    [BUILDING_ATELIER] = {"Atelier",40,1,0,0,0,0,0,3,-1,0,NULL},
    [BUILDING_BIBLI] = {"Bibliothèque",50,1,4,0,0,0,0,0,0,NULL},
    [BUILDING_MARCHE] = {"Marché",40,1,0,3,0,0,0,0,0,NULL},
    [BUILDING_CASERNE] = {"Caserne",60,2,0,0,0,0,0,0,-1,1,NULL},
    [BUILDING_MURAILLE] = {"Muraille",80,2,0,0,2,0,0,0,0,NULL}
};
