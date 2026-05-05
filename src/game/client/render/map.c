#include <ncurses.h>
#include "../render.h"
#include "camera.h"


void DrawMap(Map* map) {
    int start_y = camera_y - 2;
    if (start_y < 0) start_y = 0;
    int end_y = camera_y + camera_view_h + 2;
    if (end_y > Hauteur) end_y = Hauteur;

    for (int y = end_y - 1; y >= start_y; y--) {
        int start_x = camera_x - 2;
        if (start_x < 0) start_x = 0;
        int end_x = camera_x + camera_view_w + 2;
        if (end_x > Largeur) end_x = Largeur;

        for (int x = start_x; x < end_x; x++) {
            int sx = HexaEcranX(x, y);
            int sy = HexaEcranY(y);

            if (sx + HEX_W < 0 || sy + HEX_H < 0) continue;
            if (sx > MAP_WIDTH || sy > MAP_HEIGHT) continue;

            int style = terrain_style(map->cases[y][x].TypeDeTerrain);
            DrawHex(sx, sy, style, map->cases[y][x].TypeDeTerrain, 0, Plaine, false);

            if (map->cases[y][x].unit) {
                Unit* u = map->cases[y][x].unit;
                int color = (u->ally == 1) ? COLOR_BLUE : COLOR_RED;
                wattron(map_win, COLOR_PAIR(color) | A_BOLD);
                mvwaddch(map_win, sy + HEX_H/2 + 1 ,sx + HEX_W/2, 'U'); //place le symbole de l'unité au centre de l'hexagone -1
                wattroff(map_win, COLOR_PAIR(color) | A_BOLD);
            }

            if (map->cases[y][x].ville != NULL) {
                wattron(map_win, COLOR_PAIR(COLOR_YELLOW) | A_BOLD);
                mvwaddch(map_win, sy + HEX_H/2, sx + HEX_W/2, 'V'); //place le synbole de la ville au centre de l'hexagone 
                wattroff(map_win, COLOR_PAIR(COLOR_YELLOW) | A_BOLD);
            }
        } 
    }

    
}

void draw_cursor(int x, int y, Terrain t, Terrain t_above, bool has_above) {
    int screen_x = HexaEcranX(x, y);
    int screen_y = HexaEcranY(y);

    if (screen_x + HEX_W < 0 || screen_y + HEX_H < 0) return;
    if (screen_x > MAP_WIDTH || screen_y > MAP_HEIGHT) return;

    int style = terrain_style(t); 
    DrawHex(screen_x, screen_y, style, t, COLOR_PAIR(COLOR_PAIR_CURSOR), t_above, has_above);
}

