#include "technologies.h"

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
    int pm;
    Tech *prerequis;
} UnitDef;

extern UnitDef unit_table[UNIT_COUNT];
int unit_create(UnitType type, int x, int y,  Map* map, Game* game);