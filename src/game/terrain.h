#ifndef TERRAIN_H
#define TERRAIN_H

typedef enum {
    TERRAIN_PLAINE,
    TERRAIN_FORET,
    TERRAIN_MONTAGNE,
    TERRAIN_EAU,
    TERRAIN_DESERT,
    TERRAIN_TOUNDRA,
    TERRAIN_COUNT
} TerrainType;

typedef struct { //on peut acceder en faisant terrain_table[terrain_type].bonus_food par exemple
    int bonus_food;
    int bonus_production;
    int bonus_or;
    int bonus_science;
    int cout_pm;
} TerrainDef;

extern TerrainDef terrain_table[TERRAIN_COUNT];

#endif
