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
#define SYM_PLAINE   "ﺳ"
#define SYM_FORET    "𝈉"
#define SYM_MONTAGNE "⛰"
#define SYM_EAU      "𝁋"
#define SYM_DESERT   "ꕚ"
#define SYM_TOUNDRA  "❄"


TerrainPatterns get_terrain_patterns(Terrain t) {
    switch (t) {
        case Plaine:   return (TerrainPatterns){
            "ﺳﺳ",
            "ﺳﺳ",
            " ﺳﺳﺳ",
            "ﺳﺳﺳ   ",
            "  ﺳﺳ  ",
            "ﺳﺳﺳﺳ"
        };
        case Foret:    return (TerrainPatterns){ 
            "𝈉 ",
            "𝈉 ",
            "𝈉𝈉𝈉𝈉",
            "𝈉𝈉𝈉𝈉𝈉𝈉",
            "𝈉𝈉𝈉𝈉𝈉𝈉",
            "𝈉𝈉𝈉𝈉"
        };
        case Montagne: return (TerrainPatterns){ 
            "⛰ ",
            "⛰ ",
            " ⛰ᨒ↟",
            "↟ᨒ𖥧˚ᨒ ",
            " ᨒ𓍊⛰ ↟",
            "↟𖠰 ᨒ"
        };
        case Eau:      return (TerrainPatterns){ 
            "𝁋𝁋",
            "𝁋𝁋",
            "𝁋𝁋𝁋 ",
            "𝁋𝁋𝁋𝁋𝁋 ",
            "𝁋𝁋𝁋𝁋𝁋 ",
            "𝁋𝁋𝁋 "
        };
        case Desert:   return (TerrainPatterns){
            "☀︎ ",
            "𓂃ꕚ",
            "☀𓂃 𓂃",
            "⛱𓂃𓂀𓂃ꕚꕚꕚ",
            "𓂃⋆𓂀𓂃⛱",
            "⛱ꕚꕚ𓂀"
         };
        case Toundra:  return (TerrainPatterns){ 
            "⋆✧",
            "꙳•̩̩͙",
            "⋆꙳✧•̩̩͙",
            "₊⋆꙳•̩̩͙✧ ",
            "✧₊⋆꙳•̩̩͙ ",
            "⋆꙳•̩̩͙✧"
        };
        default:       return (TerrainPatterns){
            "  ",
            "  ",
            "     ",
            "     ",
            "     ",
            "     "
         };
    }
}

