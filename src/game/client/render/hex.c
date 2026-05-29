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

static inline void draw_labeled_marker(int sy, int sx, int dx, int dy, const char* label, int pair) {
    if (label == NULL) {
        return;
    }
    wattron(map_win, COLOR_PAIR(pair) | A_BOLD);
    draw_str(sy, sx, dx, dy, label);
    wattroff(map_win, COLOR_PAIR(pair) | A_BOLD);
}

static inline void draw_city_sprite(int sx, int sy, int map_x, int map_y, Ville* ville, Map* map) {
    const char* symbol = NULL;
    
    if (ville && ville->batiments && ((map_x + map_y) % 2 == 0) && map) {
        const char* built[10];
        int num_built = 0;
        
        if (ville->batiments->marche) built[num_built++] = "$";
        if (ville->batiments->caserne) built[num_built++] = "⚔";
        if (ville->batiments->biblioteque) built[num_built++] = "📚";
        if (ville->batiments->grenier) built[num_built++] = "🌾";      
        if (ville->batiments->atelier) built[num_built++] = "🔨";     
        if (ville->batiments->muraille) built[num_built++] = "🧱";    
        
        if (num_built > 0) {
            int rank = 0;
           
            for (int cy = (ville->y > 15 ? ville->y - 15 : 0); cy < (ville->y + 15 < MapRuntimeHauteur ? ville->y + 15 : MapRuntimeHauteur); cy++) {
                for (int cx = (ville->x > 15 ? ville->x - 15 : 0); cx < (ville->x + 15 < MapRuntimeLargeur ? ville->x + 15 : MapRuntimeLargeur); cx++) {
                    if (map->cases[cy][cx].ville == ville && ((cx + cy) % 2 == 0)) {
                        if (cx == map_x && cy == map_y) {
                            if (rank < num_built) {
                                symbol = built[rank];
                            }
                            goto found_rank;
                        }
                        rank++;
                    }
                }
            }
            found_rank:;
        }
    }

    if (symbol != NULL) {
        draw_str(sy, sx, 2, 1, "___");
        draw_str(sy, sx, 1, 2, "/   \\");
        draw_str(sy, sx, 3, 2, symbol);
        draw_str(sy, sx, 1, 3, "|[] |");
    } else {
        
        if ((map_x + map_y) % 2 == 0) {
            draw_str(sy, sx, 2, 1, "___");
            draw_str(sy, sx, 1, 2, "/   \\");
            draw_str(sy, sx, 1, 3, "|[] |");
        } else {
            
            draw_str(sy, sx, 3, 1, "/\\");
            draw_str(sy, sx, 2, 2, "|[]|");
            draw_str(sy, sx, 2, 3, "|[]|");
        }
    }
}

void DrawHex(int sx, int sy, int style, Terrain t, int border_color, Terrain t_above, bool has_above, Map* map, int map_x, int map_y) {
    TerrainPatterns p = get_terrain_patterns(t);

    int border_style = border_color ? (border_color | A_BOLD) : 0;
    bool is_cursor = border_color != 0;


    bool has_unit = (map && map_x >= 0 && map_x < MapRuntimeLargeur && map_y >= 0 && map_y < MapRuntimeHauteur && map->cases[map_y][map_x].unit);
    bool has_camp = (map && map_x >= 0 && map_x < MapRuntimeLargeur && map_y >= 0 && map_y < MapRuntimeHauteur && map->cases[map_y][map_x].camp != NULL);
    bool is_enemy = has_unit && map->cases[map_y][map_x].unit->ally == 0;
    if (is_enemy) {
        style = COLOR_PAIR(COLOR_PAIR_UNIT_BARBARIAN) | A_BOLD;
    }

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

        bool has_ville = (map && map_x >= 0 && map_x < MapRuntimeLargeur && map_y >= 0 && map_y < MapRuntimeHauteur && map->cases[map_y][map_x].ville);
        bool has_camp = (map && map_x >= 0 && map_x < MapRuntimeLargeur && map_y >= 0 && map_y < MapRuntimeHauteur && map->cases[map_y][map_x].camp);

        wattron(map_win, style);
        if (!has_ville && !has_unit) {
            draw_str(sy, sx, 1, 1, p.small_top);
        } else {
            draw_str(sy, sx, 1, 1, "   ");
            if (has_ville) {
                draw_char(sy, sx, 1, 1, 'V');
            }
            if (has_camp) {
                draw_char(sy, sx, 1, 1, 'C');
            }
        }
        if (has_camp) {
            draw_labeled_marker(sy, sx, 3, 1, "C", COLOR_PAIR_CAMP);
        }
        if (has_unit) {
            draw_labeled_marker(sy, sx, 3, 1, map->cases[map_y][map_x].unit->ally == 0 ? "B" : "U", map->cases[map_y][map_x].unit->ally == 0 ? COLOR_PAIR_UNIT_BARBARIAN : COLOR_PAIR_UNIT_ALLY);
        }

        wattron(map_win, A_UNDERLINE);
        if (!has_ville && !has_unit) {
            draw_str(sy, sx, 1, 2, p.small_bot);
        } else {
           
            draw_str(sy, sx, 1, 2, "   ");
        }
        wattroff(map_win, A_UNDERLINE);
        wattroff(map_win, style);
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
        

        bool has_ville = (map && map_x >= 0 && map_x < MapRuntimeLargeur && map_y >= 0 && map_y < MapRuntimeHauteur && map->cases[map_y][map_x].ville);
        bool has_camp = (map && map_x >= 0 && map_x < MapRuntimeLargeur && map_y >= 0 && map_y < MapRuntimeHauteur && map->cases[map_y][map_x].camp);

        wattron(map_win, style);
        if (!has_ville && !has_unit && !has_camp) {
            draw_str(sy, sx, 2, 1, p.large_r1);
            draw_str(sy, sx, 1, 2, p.large_r2);
            draw_str(sy, sx, 1, 3, p.large_r3);
        } else {
            draw_str(sy, sx, 2, 1, "    ");
            draw_str(sy, sx, 1, 2, "      ");
            draw_str(sy, sx, 1, 3, "      ");
            if (has_ville) {
                draw_city_sprite(sx, sy, map_x, map_y, map->cases[map_y][map_x].ville, map);
            }
            if (has_camp) {
                draw_char(sy, sx, 3, 2, 'C');
            }
        }
        if (has_camp) {
            draw_labeled_marker(sy, sx, 1, 2, "C", COLOR_PAIR_CAMP);
        }
        if (has_unit) {
            const char* unit_str = (map->cases[map_y][map_x].unit->ally == 0) ? "B" : "U";
            int unit_pair = (map->cases[map_y][map_x].unit->ally == 0) ? COLOR_PAIR_UNIT_BARBARIAN : COLOR_PAIR_UNIT_ALLY;
            if (!has_ville) {
                draw_labeled_marker(sy, sx, 3, 2, unit_str, unit_pair);
            }
        }
        
        wattron(map_win, A_UNDERLINE);
        if (!has_ville && !has_unit) {
            draw_str(sy, sx, 2, 4, p.large_r4);
        } else {
            draw_str(sy, sx, 2, 4, "    ");
        }
        
        if (has_ville && has_unit) {
            const char* unit_str = (map->cases[map_y][map_x].unit->ally == 0) ? "B" : "U";
            int unit_pair = (map->cases[map_y][map_x].unit->ally == 0) ? COLOR_PAIR_UNIT_BARBARIAN : COLOR_PAIR_UNIT_ALLY;
            draw_labeled_marker(sy, sx, 3, 4, unit_str, unit_pair);
        }
        }
        wattroff(map_win, A_UNDERLINE);
        wattroff(map_win, style);
    }
    