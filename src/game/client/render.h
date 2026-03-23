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

#define HEX_W 4
#define HEX_H 3
#define HEX_COL_STEP 6
#define HEX_ROW_STEP 1

extern int MAP_WIDTH;
extern int MAP_HEIGHT;
extern int UI_WIDTH;
extern int UI_HEIGHT;
extern int UI_BOTTOM_HEIGHT;

void ComputeLayout();
void draw_map(Terrain map[Hauteur][Largeur]);
void draw_cursor(int x, int y);
void draw_background();
void DrawCityUI(Map *map, int x, int y);
void draw_right_ui();
void DrawTopUi();
void DrawBottomUi();

#endif

