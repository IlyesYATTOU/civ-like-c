#include "unit.h"
#include <stdio.h>

UnitDef unit_table[UNIT_COUNT] = {
    [UNIT_COLON] = {50,0,10,0,1,2,NULL},
    [UNIT_GUERRIER] = {40,1,15,3,2,3,NULL},
};
