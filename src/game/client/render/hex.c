#include <ncurses.h>
#include "../render.h"
#include "camera.h"
int HexaEcranX(int map_x, int map_y) {
    int offset = (map_y % 2) ? (HEX_COL_STEP / 2) : 0;
    return (map_x - camera_x) * HEX_COL_STEP + offset;
}

int HexaEcranY(int map_y) {
<<<<<<< HEAD
    return UI_HEIGHT + (map_y - camera_y) * HEX_ROW_STEP;
}

static inline void draw_char(int sy, int sx, int dx, int dy, chtype ch) {
    if (ch != ' ') mvaddch(sy + dy, sx + dx, ch);
}
static inline void draw_str(int sy, int sx, int dx, int dy, const char* str) {
    mvprintw(sy + dy, sx + dx, "%s", str);
}

void DrawHex(int sx, int sy, int style, Terrain t, bool is_cursor, Terrain t_above, bool has_above) {
    TerrainPatterns p = get_terrain_patterns(t);

    int border_style = is_cursor ? (COLOR_PAIR(COLOR_PAIR_CURSOR) | A_BOLD) : 0;

    if (HEX_W == 4 && HEX_H == 3) {

        attron(border_style);
        if (is_cursor && has_above) {
            TerrainPatterns p_above = get_terrain_patterns(t_above);
            attron(A_UNDERLINE);
            mvaddch(sy + 0, sx + 1, ' ');
            mvaddch(sy + 0, sx + 2, ' ');
            draw_str(sy, sx, 1, 0, p_above.small_bot);
            attroff(A_UNDERLINE);
=======
    return (map_y - camera_y) * HEX_ROW_STEP;
}

static inline void draw_char(int sy, int sx, int dx, int dy, chtype ch) {
    if (ch != ' ') mvwaddch(map_win, sy + dy, sx + dx, ch);
}
static inline void draw_str(int sy, int sx, int dx, int dy, const char* str) {
    if (str && str[0] != '\0') {
        mvwaddnstr(map_win, sy + dy, sx + dx, str, -1);
    }
}

void DrawHex(int sx, int sy, int style, Terrain t, int border_color, Terrain t_above, bool has_above) {
    TerrainPatterns p = get_terrain_patterns(t);

    int border_style = border_color ? (border_color | A_BOLD) : 0;
    bool is_cursor = border_color != 0;

    if (HEX_W == 4 && HEX_H == 3) {

        wattron(map_win, border_style);
        if (is_cursor && has_above) {
            TerrainPatterns p_above = get_terrain_patterns(t_above);
            wattron(map_win, A_UNDERLINE);
            mvwaddch(map_win, sy + 0, sx + 1, ' ');
            mvwaddch(map_win, sy + 0, sx + 2, ' ');
            draw_str(sy, sx, 1, 0, p_above.small_bot);
            wattroff(map_win, A_UNDERLINE);
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
        } else {
            draw_char(sy, sx, 1, 0, '_');
            draw_char(sy, sx, 2, 0, '_');
        }
        draw_char(sy, sx, 0, 1, '/');
        draw_char(sy, sx, 3, 1, '\\');
        draw_char(sy, sx, 0, 2, '\\');
        draw_char(sy, sx, 3, 2, '/');
        

<<<<<<< HEAD
        attron(A_UNDERLINE);
        mvaddch(sy + 2, sx + 1, ' ');
        mvaddch(sy + 2, sx + 2, ' ');
        attroff(A_UNDERLINE);
        attroff(border_style);
        

        attron(style);
        draw_str(sy, sx, 1, 1, p.small_top);
        

        attron(A_UNDERLINE);
        draw_str(sy, sx, 1, 2, p.small_bot);
        attroff(A_UNDERLINE);
        attroff(style);
    } else {

        attron(border_style);
        if (is_cursor && has_above) {
            TerrainPatterns p_above = get_terrain_patterns(t_above);
            attron(A_UNDERLINE);
            for(int i = 2; i <= 5; i++) {
                mvaddch(sy + 0, sx + i, ' ');
            }
            draw_str(sy, sx, 2, 0, p_above.large_r4);
            attroff(A_UNDERLINE);
=======
        wattron(map_win, A_UNDERLINE);
        mvwaddch(map_win, sy + 2, sx + 1, ' ');
        mvwaddch(map_win, sy + 2, sx + 2, ' ');
        wattroff(map_win, A_UNDERLINE);
        wattroff(map_win, border_style);
        

        wattron(map_win, style);
        draw_str(sy, sx, 1, 1, p.small_top);
        

        wattron(map_win, A_UNDERLINE);
        draw_str(sy, sx, 1, 2, p.small_bot);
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
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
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

<<<<<<< HEAD
        attron(A_UNDERLINE);
        for(int i = 2; i <= 5; i++) {
            mvaddch(sy + 4, sx + i, ' ');
        }
        attroff(A_UNDERLINE);
        attroff(border_style);
        

        attron(style);
=======
        wattron(map_win, A_UNDERLINE);
        for(int i = 2; i <= 5; i++) {
            mvwaddch(map_win, sy + 4, sx + i, ' ');
        }
        wattroff(map_win, A_UNDERLINE);
        wattroff(map_win, border_style);
        

        wattron(map_win, style);
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
        draw_str(sy, sx, 2, 1, p.large_r1);
        draw_str(sy, sx, 1, 2, p.large_r2);
        draw_str(sy, sx, 1, 3, p.large_r3);
        
<<<<<<< HEAD
        attron(A_UNDERLINE);
        draw_str(sy, sx, 2, 4, p.large_r4);
        attroff(A_UNDERLINE);
        attroff(style);
=======
        wattron(map_win, A_UNDERLINE);
        draw_str(sy, sx, 2, 4, p.large_r4);
        wattroff(map_win, A_UNDERLINE);
        wattroff(map_win, style);
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
    }

    }

