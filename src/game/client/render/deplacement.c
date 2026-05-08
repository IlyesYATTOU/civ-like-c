    #include "deplacement.h"
    #include "../render.h"
    #include <stdio.h>
    #include <stdbool.h>
    #include <ncurses.h>


    /**
     * Highlights the accessible cases on the map.
     * @param map The game map.
     * @param startX The starting X coordinate.
     * @param startY The starting Y coordinate.
     * @param PMmax The maximum movement points.
     */
    void HighlightAccessibleCases(Map* map, int startX, int startY, int PMmax) {
        CaseAccessible list[Hauteur * Largeur];

        int nb = GetAccessibleCases(map, startX, startY, PMmax, list);

        for (int i = 0; i < nb; i++) {
            int x = list[i].x;
            int y = list[i].y;

            DrawHex(HexaEcranX(x), HexaEcranY(x, y), terrain_style(map->cases[y][x].TypeDeTerrain), map->cases[y][x].TypeDeTerrain, COLOR_PAIR(COLOR_GREEN), Plaine, false, map, x, y);
        
        }    
    }
