#include <ncurses.h>
#include "render.h"
#include "camera.h"
#include <string.h>

int HEX_W = HEX_MIN_W;
int HEX_H = HEX_MIN_H;
int HEX_COL_STEP = HEX_MIN_W;
int HEX_ROW_STEP = HEX_MIN_H - 1;

int MAP_WIDTH;
int MAP_HEIGHT;
int UI_WIDTH;
int UI_HEIGHT;
int UI_BOTTOM_HEIGHT;
int DetailUnit = 0; //par default la fenetre est fermee 

static const HexZoomProfile HEX_ZOOM_LEVELS[] = { 
    {4, 3, 6, 1},
    {8, 5, 12, 2}
};

static const int HEX_ZOOM_LEVEL_COUNT = (int)(sizeof(HEX_ZOOM_LEVELS) / sizeof(HEX_ZOOM_LEVELS[0]));
static int zoom_level = -1;

static int clamp_int(int value, int min_value, int max_value) {
    if (value < min_value) return min_value;
    if (value > max_value) return max_value;
    return value;
}

static int ComputeViewW(int odd_row_offset) {
    return (MAP_WIDTH - HEX_W - odd_row_offset) / HEX_COL_STEP + 1;
}

static int ComputeViewH(void) {
    return (MAP_HEIGHT - HEX_H) / HEX_ROW_STEP + 1;
}

static int select_default_zoom_level(void) {
    return 0;
}

static void apply_zoom_profile(int level) {
    const HexZoomProfile profile = HEX_ZOOM_LEVELS[level];
    HEX_W = profile.w;
    HEX_H = profile.h;
    HEX_COL_STEP = profile.col_step;
    HEX_ROW_STEP = profile.row_step;
}

void ComputeLayout() {
    UI_HEIGHT = LINES * 0.05;
    UI_BOTTOM_HEIGHT = LINES * 0.1;
    UI_WIDTH = COLS * 0.10;

    if (UI_HEIGHT < 1) UI_HEIGHT = 1;
    if (UI_BOTTOM_HEIGHT < 1) UI_BOTTOM_HEIGHT = 1;

    MAP_WIDTH = COLS - UI_WIDTH;
    MAP_HEIGHT = LINES - UI_HEIGHT - UI_BOTTOM_HEIGHT;
    if (MAP_WIDTH < HEX_MIN_W) MAP_WIDTH = HEX_MIN_W;
    if (MAP_HEIGHT < HEX_MIN_H) MAP_HEIGHT = HEX_MIN_H;

    if (zoom_level < 0) {
        zoom_level = select_default_zoom_level();
    }

    int level = clamp_int(zoom_level, 0, HEX_ZOOM_LEVEL_COUNT - 1);
    apply_zoom_profile(level);

    int odd_row_offset = HEX_COL_STEP / 2;
    int view_w = ComputeViewW(odd_row_offset);
    int view_h = ComputeViewH();

    while ((view_w < 4 || view_h < 3) && level > 0) {
        level--;
        apply_zoom_profile(level);
        odd_row_offset = HEX_COL_STEP / 2;
        view_w = ComputeViewW(odd_row_offset);
        view_h = ComputeViewH();
    }

    zoom_level = level;

    if (view_w < 1) view_w = 1;
    if (view_h < 1) view_h = 1;
    if (view_w > Largeur) view_w = Largeur;
    if (view_h > Hauteur) view_h = Hauteur;

    CameraInit(view_w, view_h);
}

static int terrain_style(Terrain t) {
    int style = 0; // On retire les couleurs des biomes par défaut
    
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


#define SYM_PLAINE   "⚘"
#define SYM_FORET    "𝈉"
#define SYM_MONTAGNE "⛰"
#define SYM_EAU      "𝁋"
#define SYM_DESERT   "ꕚ"
#define SYM_TOUNDRA  "❄"

#define PATTERN_SMALL_TOP(s) s s
#define PATTERN_SMALL_BOT(s) s s
#define PATTERN_LARGE_R1(s) s s s 
#define PATTERN_LARGE_R2(s) s s s s s 
#define PATTERN_LARGE_R3(s) s s s s s
#define PATTERN_LARGE_R4(s) s s s

typedef struct {
    const char* small_top;
    const char* small_bot;
    const char* large_r1;
    const char* large_r2;
    const char* large_r3;
    const char* large_r4;
} TerrainPatterns;

static TerrainPatterns get_terrain_patterns(Terrain t) {
    switch (t) {
        case Plaine:   return (TerrainPatterns){ PATTERN_SMALL_TOP(SYM_PLAINE), PATTERN_SMALL_BOT(SYM_PLAINE), PATTERN_LARGE_R1(SYM_PLAINE), PATTERN_LARGE_R2(SYM_PLAINE), PATTERN_LARGE_R3(SYM_PLAINE), PATTERN_LARGE_R4(SYM_PLAINE) };
        case Foret:    return (TerrainPatterns){ PATTERN_SMALL_TOP(SYM_FORET), PATTERN_SMALL_BOT(SYM_FORET), PATTERN_LARGE_R1(SYM_FORET), PATTERN_LARGE_R2(SYM_FORET), PATTERN_LARGE_R3(SYM_FORET), PATTERN_LARGE_R4(SYM_FORET) };
        case Montagne: return (TerrainPatterns){ PATTERN_SMALL_TOP(SYM_MONTAGNE), PATTERN_SMALL_BOT(SYM_MONTAGNE), PATTERN_LARGE_R1(SYM_MONTAGNE), PATTERN_LARGE_R2(SYM_MONTAGNE), PATTERN_LARGE_R3(SYM_MONTAGNE), PATTERN_LARGE_R4(SYM_MONTAGNE) };
        case Eau:      return (TerrainPatterns){ PATTERN_SMALL_TOP(SYM_EAU), PATTERN_SMALL_BOT(SYM_EAU), PATTERN_LARGE_R1(SYM_EAU), PATTERN_LARGE_R2(SYM_EAU), PATTERN_LARGE_R3(SYM_EAU), PATTERN_LARGE_R4(SYM_EAU) };
        case Desert:   return (TerrainPatterns){ PATTERN_SMALL_TOP(SYM_DESERT), PATTERN_SMALL_BOT(SYM_DESERT), PATTERN_LARGE_R1(SYM_DESERT), PATTERN_LARGE_R2(SYM_DESERT), PATTERN_LARGE_R3(SYM_DESERT), PATTERN_LARGE_R4(SYM_DESERT) };
        case Toundra:  return (TerrainPatterns){ PATTERN_SMALL_TOP(SYM_TOUNDRA), PATTERN_SMALL_BOT(SYM_TOUNDRA), PATTERN_LARGE_R1(SYM_TOUNDRA), PATTERN_LARGE_R2(SYM_TOUNDRA), PATTERN_LARGE_R3(SYM_TOUNDRA), PATTERN_LARGE_R4(SYM_TOUNDRA) };
        default:       return (TerrainPatterns){ PATTERN_SMALL_TOP("?"), PATTERN_SMALL_BOT("?"), PATTERN_LARGE_R1("?"), PATTERN_LARGE_R2("?"), PATTERN_LARGE_R3("?"), PATTERN_LARGE_R4("?") };
    }
}

static int HexaEcranX(int map_x, int map_y) {
    int offset = (map_y % 2) ? (HEX_COL_STEP / 2) : 0;
    return (map_x - camera_x) * HEX_COL_STEP + offset;
}

static int HexaEcranY(int map_y) {
    return UI_HEIGHT + (map_y - camera_y) * HEX_ROW_STEP;
}

static void DrawHex(int sx, int sy, int style, Terrain t, bool is_cursor, Terrain t_above, bool has_above) {
    #define DRAW(dx, dy, ch) do { if ((ch) != ' ') mvaddch((sy) + (dy), (sx) + (dx), (ch)); } while (0)
    #define DRAW_STR(dx, dy, str) do { mvprintw((sy) + (dy), (sx) + (dx), "%s", (str)); } while (0)

    TerrainPatterns p = get_terrain_patterns(t);

    int border_style = is_cursor ? (COLOR_PAIR(COLOR_PAIR_CURSOR) | A_BOLD) : style;

    if (HEX_W == 4 && HEX_H == 3) {
        attron(border_style);
        if (is_cursor && has_above) {
            TerrainPatterns p_above = get_terrain_patterns(t_above);
            attron(A_UNDERLINE);
            mvaddch(sy + 0, sx + 1, ' ');
            mvaddch(sy + 0, sx + 2, ' ');
            DRAW_STR(1, 0, p_above.small_bot);
            attroff(A_UNDERLINE);
        } else {
            DRAW(1, 0, '_');
            DRAW(2, 0, '_');
        }
        DRAW(0, 1, '/');
        DRAW(3, 1, '\\');
        DRAW(0, 2, '\\');
        DRAW(3, 2, '/');
        

        attron(A_UNDERLINE);
        mvaddch(sy + 2, sx + 1, ' ');
        mvaddch(sy + 2, sx + 2, ' ');
        attroff(A_UNDERLINE);
        attroff(border_style);
        

        attron(style);
        DRAW_STR(1, 1, p.small_top);
        

        attron(A_UNDERLINE);
        DRAW_STR(1, 2, p.small_bot);
        attroff(A_UNDERLINE);
        attroff(style);
    } 
    else {
        attron(border_style);
        if (is_cursor && has_above) {
            TerrainPatterns p_above = get_terrain_patterns(t_above);
            attron(A_UNDERLINE);
            for(int i = 2; i <= 5; i++) {
                mvaddch(sy + 0, sx + i, ' ');
            }
            DRAW_STR(2, 0, p_above.large_r4);
            attroff(A_UNDERLINE);
        } else {
            DRAW(2, 0, '_');
            DRAW(3, 0, '_');
            DRAW(4, 0, '_');
            DRAW(5, 0, '_');
        }
        DRAW(1, 1, '/');
        DRAW(6, 1, '\\');
        DRAW(0, 2, '/');
        DRAW(7, 2, '\\');
        DRAW(0, 3, '\\');
        DRAW(7, 3, '/');
        DRAW(1, 4, '\\');
        DRAW(6, 4, '/');
        

        attron(A_UNDERLINE);
        for(int i = 2; i <= 5; i++) {
            mvaddch(sy + 4, sx + i, ' ');
        }
        attroff(A_UNDERLINE);
        attroff(border_style);
        

        attron(style);
        DRAW_STR(2, 1, p.large_r1);
        DRAW_STR(1, 2, p.large_r2);
        DRAW_STR(1, 3, p.large_r3);
        
        attron(A_UNDERLINE);
        DRAW_STR(2, 4, p.large_r4);
        attroff(A_UNDERLINE);
        attroff(style);
    }

    #undef DRAW
    #undef DRAW_STR
}

void draw_background() { // Dessine le fond de la carte en remplissant la zone de la carte avec des espaces.
    // Plus de couleur de fond verte
    for (int y = UI_HEIGHT; y < UI_HEIGHT + MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            mvaddch(y, x, ' ');
        }
    }
}

void DrawTopUi() { // Dessine une interface utilisateur en haut de l'écran. Affiche des informations sur le jeu, le tour actuel, etc.
    attron(A_DIM);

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

void draw_right_ui() {  // Dessine une interface utilisateur à droite de l'écran. Affiche des informations sur les unités, les ressources, etc.
    attron(A_DIM);

    int start_x = MAP_WIDTH;

    for (int y = UI_HEIGHT; y < LINES - UI_BOTTOM_HEIGHT; y++) {
        for (int x = start_x; x < COLS; x++) {
            mvaddch(y, x, ' ');
        }
    }

    for (int y = UI_HEIGHT; y < LINES - UI_BOTTOM_HEIGHT; y++) {
        mvaddch(y, start_x, '|');
    }

    attroff(A_DIM);
}

void DrawBottomUi() {// Dessine une interface utilisateur en bas de l'écran. Affiche des informations sur les commandes disponibles, etc.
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
    
    attron(A_BOLD);
    int x = (COLS - strlen("Entrer : Selectionner | Flèches : Déplacer le curseur | +/- : Zoom | Q : Quitter"))/2;  
    int y = LINES - UI_BOTTOM_HEIGHT + 1;
    mvprintw(y,x, "Entrer : Selectionner | Flèches : Déplacer le curseur | +/- : Zoom | Q : Quitter");
    attroff(A_BOLD);

    attroff(A_DIM);
}

void DrawMap(Terrain map[Hauteur][Largeur]) {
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



void DrawUnitUI(int x, int y) { // Dessine une interface utilisateur spécifique pour une unité à la position (x, y) sur la carte. Affiche des informations sur l'unité, ses points de vie, etc.
    if (DetailUnit == 0) {
        return; // Si le niveau de détail est à 0, ne rien afficher.
    }
    int screen_x = HexaEcranX(x, y);
    int screen_y = HexaEcranY(y);
    if (screen_x + 15 > MAP_WIDTH) { //depasse a droite => rendre a gauche du curseur
        if (screen_y - 10 < UI_HEIGHT) { // si on depasse en haut , on affiche en bas du curseur
            for (int i = 1; i < 11; i++) {
                for (int j = 1; j < 15; j++) {
                    mvaddch(screen_y + i, screen_x - j, ' ');
                }
            }
        } else { //sinon afficher a gauche/haut du curseur
        for (int i = 0; i < 10; i++) {
            for (int j = 1; j < 15; j++) {
                mvaddch(screen_y - i, screen_x - j, ' ');
            }
        }
    }
    }
    else { //sinon afficher a droite/haut du curseur
            if (screen_y - 10 < UI_HEIGHT) { // si on depasse en haut , on affiche en bas du curseur
                for (int i = 1; i < 11; i++) {
                    for (int j = 1; j < 15; j++) {
                        mvaddch(screen_y + i, screen_x + j, ' ');
                    }
                }
            } 
            else { //sinon afficher a droite/haut du curseur
                for (int i = 0; i < 10; i++) {
                    for (int j = 1; j < 15; j++) {
                        mvaddch(screen_y - i, screen_x + j + 1, ' ');
                    }
                }    
        }
    }    
}


void draw_cursor(int x, int y, Terrain t, Terrain t_above, bool has_above) { // Surbrille la case de l'hexagone sélectionné
    int screen_x = HexaEcranX(x, y);
    int screen_y = HexaEcranY(y);

    if (screen_x < 0 || screen_x + HEX_W > MAP_WIDTH || screen_y < UI_HEIGHT || screen_y + HEX_H > UI_HEIGHT + MAP_HEIGHT)
        return;

    int style = terrain_style(t); 
    DrawHex(screen_x, screen_y, style, t, true, t_above, has_above);
}

void AdjustHexZoom(int delta) { // Ajuste le niveau de zoom des hexagones en fonction du delta (positif pour zoomer, négatif pour dézoomer).
    int new_level = zoom_level + delta; // Calcule le nouveau niveau de zoom en ajoutant le delta au niveau actuel.
    zoom_level = new_level % HEX_ZOOM_LEVEL_COUNT; // Assure que le niveau de zoom reste dans les limites valides.
    ComputeLayout(); // Recalcule la disposition de l'interface utilisateur et de la carte en fonction du nouveau niveau de zoom.
}
