#include <ncurses.h>
#include "render.h"
#include "camera.h"


int MAP_WIDTH;
int MAP_HEIGHT;
int UI_WIDTH;
int UI_HEIGHT;
int UI_BOTTOM_HEIGHT;

void ComputeLayout() {
    UI_HEIGHT = LINES * 0.05;        // bandeau haut
    UI_BOTTOM_HEIGHT = LINES * 0.1; // bandeau bas
    UI_WIDTH  = COLS * 0.10;         // panneau droit
    MAP_WIDTH  = COLS - UI_WIDTH;
    MAP_HEIGHT = LINES - UI_HEIGHT - UI_BOTTOM_HEIGHT;


    int odd_row_offset = HEX_COL_STEP / 2;
    int view_w = (MAP_WIDTH - HEX_W - odd_row_offset) / HEX_COL_STEP + 1;
    int view_h = MAP_HEIGHT - HEX_H + 1;

    if (view_w < 1) view_w = 1;
    if (view_h < 1) view_h = 1;

    camera_set_viewport(
        view_w,
        view_h
    );
}

static short terrain_color_pair(Terrain t) {
    switch (t) {
        case Plaine: return COLOR_PAIR_PLAINE;
        case Foret: return COLOR_PAIR_FORET;
        case Montagne: return COLOR_PAIR_MONTAGNE;
        case Eau: return COLOR_PAIR_EAU;
        case Desert: return COLOR_PAIR_DESERT;
        case Toundra: return COLOR_PAIR_TOUNDRA;
        default: return COLOR_PAIR_PLAINE;
    }
}

static int terrain_style(Terrain t) {
    int style = COLOR_PAIR(terrain_color_pair(t));

    switch (t) {
        case Plaine:
            style |= A_BOLD;
            break;
        case Foret:
            style |= A_DIM;
            break;
        default:
            break;
    }

    return style;
}

static char terrain_glyph(Terrain t) {
    switch (t) {
        case Plaine:   return '.';
        case Foret:    return 'F';
        case Montagne: return 'M';
        case Eau:      return '~';
        case Desert:   return 'D';
        case Toundra:  return 'T';
        default:       return '?';
    }
}

static int hex_screen_x(int map_x, int map_y) {
    int offset = (map_y % 2) ? 3 : 0;
    return (map_x - camera_x) * HEX_COL_STEP + offset;
}

static int hex_screen_y(int map_y) {
    return  UI_HEIGHT + (map_y - camera_y) * HEX_ROW_STEP;
}


void draw_hex(int sx, int sy, int style, char glyph) {
    attron(style);

    mvaddch(sy, sx + 1, '_');
    mvaddch(sy, sx + 2, '_');

    mvaddch(sy + 1, sx, '/');
    mvaddch(sy + 1, sx + 1, glyph);
    mvaddch(sy + 1, sx + 2, ' ');
    mvaddch(sy + 1, sx + 3, '\\');

    mvaddch(sy + 2, sx, '\\');
    mvaddch(sy + 2, sx + 1, '_');
    mvaddch(sy + 2, sx + 2, '_');
    mvaddch(sy + 2, sx + 3, '/');

    attroff(style);
}

void DrawTopUi() {
    attron(A_DIM);

    // zone top UI (remplissage)
    for (int y = 0; y < UI_HEIGHT; y++) {
        for (int x = 0; x < COLS; x++) {
            mvaddch(y, x, ' ');
        }
    }

    for (int x = 0; x < COLS; x++) {
        mvaddch(UI_HEIGHT - 1, x, '=');
    }

    mvaddch(UI_HEIGHT - 1, 0, '+');
    mvaddch(UI_HEIGHT - 1, COLS - 1, '+');

    attroff(A_DIM);
}

void draw_right_ui() {
    attron(A_DIM);

    int start_x = MAP_WIDTH;

    for (int y = UI_HEIGHT; y < LINES - UI_BOTTOM_HEIGHT; y++) {
        for (int x = start_x; x < COLS; x++) {
            mvaddch(y, x, ' ');
        }
    }

    // bordure verticale
    for (int y = UI_HEIGHT; y < LINES - UI_BOTTOM_HEIGHT; y++) {
        mvaddch(y, start_x, '|');
    }

    attroff(A_DIM);
}

void DrawBottomUi() {
    attron(A_DIM);

    int start_y = LINES - UI_BOTTOM_HEIGHT;
    for (int y = start_y; y < LINES; y++) {
        for (int x = 0; x < COLS; x++) {
            mvaddch(y, x, ' ');
        }
    }

    for (int x = 0; x < COLS; x++) {
        mvaddch(start_y, x, '=');
    }

    mvaddch(start_y, 0, '+');
    mvaddch(start_y, COLS - 1, '+');

    attroff(A_DIM);
}



//return  UI_HEIGHT + (map_y - camera_y) * HEX_ROW_STEP;

void draw_map(Terrain map[Hauteur][Largeur]) {
    int start_y = camera_y;
    int end_y = camera_y + camera_view_h + 1;
    if (end_y > Hauteur) end_y = Hauteur;

    for (int y = start_y; y < end_y; y++) {
        int start_x = camera_x;
        int end_x = camera_x + camera_view_w + 1;
        if (end_x > Largeur) end_x = Largeur;

        for (int x = start_x; x < end_x; x++) {
            int sx = hex_screen_x(x, y);
            int sy = hex_screen_y(y);

            if (sx < 0 || sy < UI_HEIGHT)
                continue;

            if (sx + HEX_W > MAP_WIDTH || sy + HEX_H > UI_HEIGHT + MAP_HEIGHT)
                continue;

            int style = terrain_style(map[y][x]);
            char glyph = terrain_glyph(map[y][x]);

            draw_hex(sx, sy, style, glyph);
        }
    }
}



void draw_cursor(int x, int y) {
    int screen_x = hex_screen_x(x, y);
    int screen_y = hex_screen_y(y);

    if (screen_x < 0 || screen_x + HEX_W > MAP_WIDTH || screen_y < UI_HEIGHT || screen_y + HEX_H > UI_HEIGHT + MAP_HEIGHT)
        return;

    attron(COLOR_PAIR(COLOR_PAIR_CURSOR) | A_BOLD);
    mvaddch(screen_y + 1, screen_x + 1, 'x');
    attroff(COLOR_PAIR(COLOR_PAIR_CURSOR) | A_BOLD);
}