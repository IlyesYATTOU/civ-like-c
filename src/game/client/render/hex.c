#include <ncurses.h>
#include "../render.h"
#include "camera.h"

int HexaEcranX(int map_x) {
    return (map_x - camera_x) * HEX_COL_STEP;
}

int HexaEcranY(int map_x, int map_y) {
    int offset = (map_x % 2) ? (HEX_ROW_STEP / 2) : 0;  // Décalage basé sur x (colonne impaire)
    return (map_y - camera_y) * HEX_ROW_STEP + offset;
}

static inline void draw_char(int sy, int sx, int dx, int dy, chtype ch) { 
    if (ch != ' ') mvwaddch(map_win, sy + dy, sx + dx, ch);
}
static inline void draw_str(int sy, int sx, int dx, int dy, const char* str) {//
    if (str && str[0] != '\0') {
        mvwaddnstr(map_win, sy + dy, sx + dx, str, -1);
    }
}

void DrawHex(int sx, int sy, int style, Terrain t, int border_color, Terrain t_above, bool has_above, Map* map, int map_x, int map_y) {
    TerrainPatterns p = get_terrain_patterns(t);

    int border_style = border_color ? (border_color | A_BOLD) : 0;
    bool is_cursor = border_color != 0;

    if (HEX_W == 5 && HEX_H == 3) {

        wattron(map_win, border_style);
        if (is_cursor && has_above) {
            TerrainPatterns p_above = get_terrain_patterns(t_above);
            wattron(map_win, A_UNDERLINE);
            for (int i = 1; i <= 3; i++) {
                mvwaddch(map_win, sy + 0, sx + i, ' ');
            }
            draw_str(sy, sx, 1, 0, p_above.small_bot);
            wattroff(map_win, A_UNDERLINE);
        } else {
            for (int i = 1; i <= 3; i++) {
                draw_char(sy, sx, i, 0, '_');
            }
        }
        draw_char(sy, sx, 0, 1, '/');
        draw_char(sy, sx, 4, 1, '\\');

        draw_char(sy, sx, 0, 2, '\\');
        draw_char(sy, sx, 4, 2, '/');

        wattron(map_win, A_UNDERLINE);
        for (int i = 1; i <= 3; i++) {
            mvwaddch(map_win, sy + 2, sx + i, ' ');
        }
        wattroff(map_win, A_UNDERLINE);
        wattroff(map_win, border_style);

        wattron(map_win, style);
        draw_str(sy, sx, 1, 1, p.small_top);

        wattron(map_win, A_UNDERLINE);
        draw_str(sy, sx, 1, 2, p.small_bot);
        wattroff(map_win, A_UNDERLINE);
        wattroff(map_win, style);

        if (map && map_x >= 0 && map_x < Largeur &&
            map_y >= 0 && map_y < Hauteur)
        {
            if (map->cases[map_y][map_x].ville)
                draw_char(sy, sx, 1, 1, 'V');

            if (map->cases[map_y][map_x].unit)
                draw_char(sy, sx, 3, 1, 'U');
        }
    } else {

        wattron(map_win, border_style);
        if (is_cursor && has_above) {
            TerrainPatterns p_above = get_terrain_patterns(t_above);
            wattron(map_win, A_UNDERLINE);
            for(int i = 2; i <= 5; i++) {
                mvwaddch(map_win, sy + 0, sx + i, ' ');
            }
            draw_str(sy, sx, 2, 0, p_above.large_r4);
            wattroff(map_win, A_UNDERLINE);
        } else {
            draw_char(sy, sx, 2, 0, '_');
            draw_char(sy, sx, 3, 0, '_');
            draw_char(sy, sx, 4, 0, '_');
            draw_char(sy, sx, 5, 0, '_');
        }
        draw_char(sy, sx, 1, 1, '/');
        draw_char(sy, sx, 6, 1, '\\');
        draw_char(sy, sx, 0, 2, '/');
        draw_char(sy, sx, 7, 2, '\\');

        draw_char(sy, sx, 0, 3, '\\');
        draw_char(sy, sx, 7, 3, '/');
        draw_char(sy, sx, 1, 4, '\\');
        draw_char(sy, sx, 6, 4, '/');

        wattron(map_win, A_UNDERLINE);
        for(int i = 2; i <= 5; i++) {
            mvwaddch(map_win, sy + 4, sx + i, ' ');
        }
        wattroff(map_win, A_UNDERLINE);
        wattroff(map_win, border_style);
        

        wattron(map_win, style);
        draw_str(sy, sx, 2, 1, p.large_r1);
        draw_str(sy, sx, 1, 2, p.large_r2);
        draw_str(sy, sx, 1, 3, p.large_r3);
        
        wattron(map_win, A_UNDERLINE);
        draw_str(sy, sx, 2, 4, p.large_r4);
        wattroff(map_win, A_UNDERLINE);
        wattroff(map_win, style);

        if (map && map_x >= 0 && map_x < Largeur &&
            map_y >= 0 && map_y < Hauteur)
        {

            //            "𝈉 ",
            //"𝈉 ",
            // "𝈉___",
            //"𝈉/   \𝈉",
            //"𝈉|[] |𝈉𝈉",
            // "𝈉𝈉𝈉𝈉"

            if (map->cases[map_y][map_x].ville) {
                    wattron(map_win, style);
                    draw_str(sy, sx, 2, 1,  "___");
                    draw_str(sy, sx, 1, 2, "/   \\");
                    wattroff(map_win, A_UNDERLINE);
                    draw_str(sy, sx, 1, 3, "|[] |");
                    wattroff(map_win, A_UNDERLINE);
                    wattroff(map_win, style);
            }

            if (map->cases[map_y][map_x].unit)
                draw_char(sy, sx, 4, 4, 'U');
        }
    }
    }

