#include <ncurses.h>
#include "render.h"

#define HEX_W 8
#define HEX_H 3
#define HEX_ROW_STEP HEX_H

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


void draw_hex(int screen_y, int screen_x, int map_x, int map_y, char c, Map *map) {

    if (map->Villes[map_y][map_x] != 0) {
        mvprintw(screen_y,     screen_x, " ___  ");
        mvprintw(screen_y + 1, screen_x, "/ %c \\ ", c);
        mvprintw(screen_y + 2, screen_x, "\\_V_/ ");
    } else {
        mvprintw(screen_y,     screen_x, " ___  ");
        mvprintw(screen_y + 1, screen_x, "/ %c \\ ", c);
        mvprintw(screen_y + 2, screen_x, "\\___/ ");
    }
}


void draw_map(Terrain map[Hauteur][Largeur], Map *MapJeu) {

    for (int y = 0; y < Hauteur; y++) {
        for (int x = 0; x < Largeur; x++) {

            char c;

            switch (map[y][x]) {
                case Plaine:   c = '.'; break;
                case Foret:    c = 'F'; break;
                case Montagne: c = 'M'; break;
                case Eau:      c = '~'; break;
                case Desert:   c = 'D'; break;
                case Toundra:  c = 'T'; break;
                default:       c = '?';
            }

            int offset = (y % 2) ? (HEX_W / 2) : 0;

            int screen_x = x * HEX_W + offset;
            int screen_y = y * HEX_H;

            int style = terrain_style(map[y][x]);
            attron(style);
            draw_hex(screen_y, screen_x, x, y, c, MapJeu);
            attroff(style);
        }
    }
}


void draw_cursor(int x, int y) {


    int offset = (y % 2) ? (HEX_W / 2) : 0;

    int screen_x = x * HEX_W + offset;
    int screen_y = y * HEX_H;

    attron(COLOR_PAIR(COLOR_PAIR_CURSOR) | A_BOLD);
    mvprintw(screen_y + 1, screen_x + 2, "x");
    attroff(COLOR_PAIR(COLOR_PAIR_CURSOR) | A_BOLD);
}