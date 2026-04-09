#include <ncurses.h>
#include "../render.h"


int terrain_style(Terrain t) {
    int style = 0; 
    
    switch (t) {
        case Plaine:
            style = COLOR_PAIR(COLOR_PAIR_PLAINE) | A_BOLD;
            break;
        case Foret:
            style = COLOR_PAIR(COLOR_PAIR_FORET) | A_DIM;
            break;
        case Montagne:
            style = COLOR_PAIR(COLOR_PAIR_MONTAGNE);
            break;
        case Eau:
            style = COLOR_PAIR(COLOR_PAIR_EAU);
            break;
        case Desert:
            style = COLOR_PAIR(COLOR_PAIR_DESERT);
            break;
        case Toundra:
            style = COLOR_PAIR(COLOR_PAIR_TOUNDRA);
            break;
        default:
            break;
    }

    return style;
}

// Symboles pour chaque type de terrain (Modifiable)
#define SYM_PLAINE   "⚘"
#define SYM_FORET    "𝈉"
#define SYM_MONTAGNE "⛰"
#define SYM_EAU      "𝁋"
#define SYM_DESERT   "ꕚ"
#define SYM_TOUNDRA  "❄"

// ici on definit les paterns pour mieux les mettres a jours a la main (maximiser le nombre de caracteres par case pour eviter les trous dans les hexagones) 
#define PATTERN_SMALL_TOP(s) s s
#define PATTERN_SMALL_BOT(s) s s
#define PATTERN_LARGE_R1(s) s s s 
#define PATTERN_LARGE_R2(s) s s s s s 
#define PATTERN_LARGE_R3(s) s s s s s
#define PATTERN_LARGE_R4(s) s s s



TerrainPatterns get_terrain_patterns(Terrain t) {
    switch (t) {
        case Plaine:   return (TerrainPatterns){ PATTERN_SMALL_TOP(SYM_PLAINE), PATTERN_SMALL_BOT(SYM_PLAINE), PATTERN_LARGE_R1(SYM_PLAINE), PATTERN_LARGE_R2(SYM_PLAINE), PATTERN_LARGE_R3(SYM_PLAINE), PATTERN_LARGE_R4(SYM_PLAINE) };
        case Foret:    return (TerrainPatterns){ PATTERN_SMALL_TOP(SYM_FORET), PATTERN_SMALL_BOT(SYM_FORET), PATTERN_LARGE_R1(SYM_FORET), PATTERN_LARGE_R2(SYM_FORET), PATTERN_LARGE_R3(SYM_FORET), PATTERN_LARGE_R4(SYM_FORET) };
        case Montagne: return (TerrainPatterns){ PATTERN_SMALL_TOP(SYM_MONTAGNE), PATTERN_SMALL_BOT(SYM_MONTAGNE), PATTERN_LARGE_R1(SYM_MONTAGNE), PATTERN_LARGE_R2(SYM_MONTAGNE), PATTERN_LARGE_R3(SYM_MONTAGNE), PATTERN_LARGE_R4(SYM_MONTAGNE) };
        case Eau:      return (TerrainPatterns){ PATTERN_SMALL_TOP(SYM_EAU), PATTERN_SMALL_BOT(SYM_EAU), PATTERN_LARGE_R1(SYM_EAU), PATTERN_LARGE_R2(SYM_EAU), PATTERN_LARGE_R3(SYM_EAU), PATTERN_LARGE_R4(SYM_EAU) };
        case Desert:   return (TerrainPatterns){ PATTERN_SMALL_TOP(SYM_DESERT), PATTERN_SMALL_BOT(SYM_DESERT), PATTERN_LARGE_R1(SYM_DESERT), PATTERN_LARGE_R2(SYM_DESERT), PATTERN_LARGE_R3(SYM_DESERT), PATTERN_LARGE_R4(SYM_DESERT) };
        case Toundra:  return (TerrainPatterns){ PATTERN_SMALL_TOP(SYM_TOUNDRA), PATTERN_SMALL_BOT(SYM_TOUNDRA), PATTERN_LARGE_R1(SYM_TOUNDRA), PATTERN_LARGE_R2(SYM_TOUNDRA), PATTERN_LARGE_R3(SYM_TOUNDRA), PATTERN_LARGE_R4(SYM_TOUNDRA) };
        default:       return (TerrainPatterns){ PATTERN_SMALL_TOP("?"), PATTERN_SMALL_BOT("?"), PATTERN_LARGE_R1("?"), PATTERN_LARGE_R2("?"), PATTERN_LARGE_R3("?"), PATTERN_LARGE_R4("?") };
    }
}

