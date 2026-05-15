#include "terrain.h"

TerrainDef terrain_table[TERRAIN_COUNT] = {
    [TERRAIN_PLAINE] = {2,1,0,0,1},
    [TERRAIN_FORET] = {1,2,0,0,2},
    [TERRAIN_MONTAGNE] = {0,3,0,1,3},
    [TERRAIN_EAU] = {1,0,1,0,-1},
    [TERRAIN_DESERT] = {0,0,1,0,1},
    [TERRAIN_TOUNDRA] = {1,1,0,0,1}
};
