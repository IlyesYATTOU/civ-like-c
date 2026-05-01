<<<<<<< HEAD
#include <ncurses.h>
#include "../render.h"
#include "camera.h"
void DrawMap(Terrain map[Hauteur][Largeur]) { // Dessine la carte en affichant les hexagones visibles dans la zone de la carte, en fonction de la position de la caméra. Itère sur les cases visibles et appelle DrawHex pour dessiner chaque hexagone.
    int start_y = camera_y;
    int end_y = camera_y + camera_view_h + 1;
    if (end_y > Hauteur) end_y = Hauteur;

    for (int y = end_y - 1; y >= start_y; y--) {
        int start_x = camera_x;
        int end_x = camera_x + camera_view_w + 1;
        if (end_x > Largeur) end_x = Largeur;

        for (int x = start_x; x < end_x; x++) {
            int sx = HexaEcranX(x, y);
            int sy = HexaEcranY(y);

            if (sx < 0 || sy < UI_HEIGHT) continue;
            if (sx + HEX_W > MAP_WIDTH || sy + HEX_H > UI_HEIGHT + MAP_HEIGHT) continue;

            int style = terrain_style(map[y][x]);
            DrawHex(sx, sy, style, map[y][x], false, Plaine, false);
        }
    }
}



void draw_cursor(int x, int y, Terrain t, Terrain t_above, bool has_above) { // Surbrille la case de l'hexagone sélectionné en redessinant la case avec un style de dessin différent (par exemple, en utilisant une couleur différente ou en ajoutant un soulignement). Prend en compte le terrain de la case sélectionnée et éventuellement le terrain au-dessus pour ajuster le style de dessin.
    int screen_x = HexaEcranX(x, y);
    int screen_y = HexaEcranY(y);

    if (screen_x < 0 || screen_x + HEX_W > MAP_WIDTH || screen_y < UI_HEIGHT || screen_y + HEX_H > UI_HEIGHT + MAP_HEIGHT)
        return;

    int style = terrain_style(t); 
    DrawHex(screen_x, screen_y, style, t, true, t_above, has_above);
}

=======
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

>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
