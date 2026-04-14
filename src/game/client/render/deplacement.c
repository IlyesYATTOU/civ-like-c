    #include "deplacement.h"
    #include "../render.h"
    #include <stdio.h>
    #include <stdbool.h>
    #include <ncurses.h>

    void HighlightAccessibleCases(Map* map, int startX, int startY, int PMmax) {
        CaseAccessible list[Hauteur * Largeur];

        int nb = GetAccessibleCases(map, startX, startY, PMmax, list);

        for (int i = 0; i < nb; i++) {
            int x = list[i].x;
            int y = list[i].y;
            int pmRestant = list[i].pmRestant;
            int styleBorder = 0;
            
            if (pmRestant == 0) {
                styleBorder = COLOR_PAIR(COLOR_PAIR_CURSOR); //rouge 
            }
            else if (pmRestant == 1) {
                styleBorder = COLOR_PAIR(COLOR_PAIR_DESERT); //jaune
            }
            else styleBorder = COLOR_PAIR(COLOR_PAIR_PLAINE); //vert

            DrawHex(HexaEcranX(x, y), HexaEcranY(y), terrain_style(map->cases[y][x].TypeDeTerrain), map->cases[y][x].TypeDeTerrain, styleBorder, Plaine, false);
            
        }    }
