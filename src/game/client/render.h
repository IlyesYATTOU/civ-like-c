#ifndef RENDER_H
#define RENDER_H

#include "../map.h"

#define COLOR_PAIR_PLAINE   1
#define COLOR_PAIR_FORET    2
#define COLOR_PAIR_MONTAGNE 3
#define COLOR_PAIR_EAU      4
#define COLOR_PAIR_DESERT   5
#define COLOR_PAIR_TOUNDRA  6
#define COLOR_PAIR_CURSOR   7

void draw_map(Terrain map[Hauteur][Largeur], Map *MapJeu);
void draw_cursor(int x, int y);
void draw_background();
void DrawCityUI(Map *map, int x, int y);

#endif