#include <ncurses.h>
#include "../render.h"
#include "camera.h"

void DrawHexCoords(int sx, int sy, int x, int y) {
    char buf[16];

    if (HEX_W <= 6) {
        // Format compact
        snprintf(buf, sizeof(buf), "%d,%d", x, y);

        // Attention à ne pas déborder
        mvwaddnstr(map_win, sy + 1, sx + 0, buf, 4);
    } else {
        // Mode zoom → plus lisible
        char buf1[8], buf2[8];

        snprintf(buf1, sizeof(buf1), "x:%d", x);
        snprintf(buf2, sizeof(buf2), "y:%d", y);

        mvwaddstr(map_win, sy + 1, sx + 2, buf1);
        mvwaddstr(map_win, sy + 2, sx + 2, buf2);
    }
}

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
            int sx = HexaEcranX(x);
            int sy = HexaEcranY(x, y);

            if (sx + HEX_W < 0 || sy + HEX_H < 0) continue;
            if (sx > MAP_WIDTH || sy > MAP_HEIGHT) continue;

            int style = terrain_style(map->cases[y][x].TypeDeTerrain);
            DrawHex(sx, sy, style, map->cases[y][x].TypeDeTerrain, 0, Plaine, false);

            DrawHexCoords(sx, sy, x, y);

            if (HEX_W <= 6) { // Mode dezoom
               
                if (map->cases[y][x].ville != NULL) {
                    mvwaddstr(map_win, sy + 2, sx + 1, "🏰"); // Ville au centre en bas
                }
                if (map->cases[y][x].unit != NULL) {
                    mvwaddstr(map_win, sy + 1, sx + 1, "🧑"); // Unité au dessus
                }
            } else {// Mode zoom - Affichage fixe
                
                if (map->cases[y][x].ville != NULL) {
                    Ville* v = map->cases[y][x].ville;
                    mvwaddstr(map_win, sy + 3, sx + 3, "🏰"); // Ville au centre en bas
                    
                    if (v->batiments->grenier)     { mvwaddstr(map_win, sy + 1, sx + 2, "🌾"); }
                    if (v->batiments->atelier)     { mvwaddstr(map_win, sy + 1, sx + 4, "⚒"); }
                    if (v->batiments->biblioteque) { mvwaddstr(map_win, sy + 2, sx + 1, "📖"); }
                    if (v->batiments->marche)      { mvwaddstr(map_win, sy + 2, sx + 5, "⚖"); }
                    if (v->batiments->caserne)     { mvwaddstr(map_win, sy + 3, sx + 1, "⚔"); }
                    if (v->batiments->muraille)    { mvwaddstr(map_win, sy + 3, sx + 5, "🧱"); }
                }

                if (map->cases[y][x].unit != NULL) {
                    mvwaddstr(map_win, sy + 2, sx + 3, "🧑"); // Unité juste au dessus du point central
                }
            }
        } 
    }

    
}

void draw_cursor(int x, int y, Terrain t, Terrain t_above, bool has_above) {
    int screen_x = HexaEcranX(x);
    int screen_y = HexaEcranY(x, y);

    if (screen_x + HEX_W < 0 || screen_y + HEX_H < 0) return;
    if (screen_x > MAP_WIDTH || screen_y > MAP_HEIGHT) return;

    int style = terrain_style(t); 
    DrawHex(screen_x, screen_y, style, t, COLOR_PAIR(COLOR_PAIR_CURSOR), t_above, has_above);
}

