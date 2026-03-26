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
    MAP_WIDTH  = COLS - UI_WIDTH; // zone de la carte
    MAP_HEIGHT = LINES - UI_HEIGHT - UI_BOTTOM_HEIGHT; // zone de la carte


    int odd_row_offset = HEX_COL_STEP / 2; // Décalage horizontal pour les lignes impaires (hexagones décalés)
    int view_w = (MAP_WIDTH - HEX_W - odd_row_offset) / HEX_COL_STEP + 1; // Nombre d'hexagones visibles horizontalement, en tenant compte de la largeur d'un hexagone et du décalage pour les lignes impaires
    int view_h = MAP_HEIGHT - HEX_H; // Nombre d'hexagones visibles verticalement, en tenant compte de la hauteur d'un hexagone. Le "+1" permet d'afficher une ligne partielle d'hexagones en bas de l'écran, ce qui améliore l'esthétique lors du déplacement de la caméra.

    if (view_w < 1) view_w = 1;
    if (view_h < 1) view_h = 1;

    CameraInit(
        view_w,
        view_h
    );
}

static short terrain_color_pair(Terrain t) {
    switch (t) {
        case Plaine: return COLOR_PAIR_PLAINE; // Associe chaque type de terrain à une paire de couleurs définie dans init_ncurses(). Ces constantes sont utilisées pour appliquer les styles de dessin appropriés à chaque type de terrain lors du rendu de la carte.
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
            style |= A_BOLD; //A_BOLD permet d'afficher en gras
            break;
        case Foret:
            style |= A_DIM; //A_DIM permet d'afficher en dim (moins lumineux que le normal)
            break;
        default:
            break;
    }

    return style;
}

static char terrain_glyph(Terrain t) { // Retourne le caractère à afficher pour un type de terrain donné. Les plaines sont affichées en gras, les forêts en dim, et les autres terrains en normal.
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

//static signifit que la fonction est privée à ce fichier et ne peut pas être utilisée ailleurs.
static int HexaEcranX(int map_x, int map_y) { //Calcul de la position horizontale à l'écran d'un hexagone en fonction de sa coordonnée map_x, map_y et de la position de la caméra. Les hexagones sur les lignes impaires sont décalés de 3 caractères vers la droite..
    int offset = (map_y % 2) ? 3 : 0; // Décalage pour les lignes impaires (? signifite "ternaire" : c'est une expression qui retourne 3 si map_y est impair, sinon 0)
    return (map_x - camera_x) * HEX_COL_STEP + offset; // La position à l'écran est calculée en fonction de la coordonnée map_x, de la position de la caméra (camera_x) et du pas horizontal entre les hexagones (HEX_COL_STEP). Le décalage est ajouté pour les lignes impaires afin de créer l'effet de tuiles hexagonales.
}

static int HexaEcranY(int map_y) { //Calcul de la position verticale à l'écran d'un hexagone en fonction de sa coordonnée map_y et de la position de la caméra.
    return  UI_HEIGHT + (map_y - camera_y) * HEX_ROW_STEP; 
}


void DrawHex(int sx, int sy, int style, char glyph) { // Dessine un hexagone à la position (sx, sy) avec le style et le glyphe spécifiés.
    attron(style);

    mvaddch(sy, sx + 1, '_'); //nvaddch permet de dessiner un caractère à une position spécifique sur l'écran. Ici, on dessine la partie supérieure de l'hexagone en utilisant des caractères comme '_' pour créer la forme hexagonale. Le glyphe est dessiné au centre de l'hexagone, et les autres caractères sont utilisés pour dessiner les bords de l'hexagone.
    mvaddch(sy, sx + 2, '_');

    mvaddch(sy + 1, sx, '/');
    mvaddch(sy + 1, sx + 1, glyph);
    mvaddch(sy + 1, sx + 2, ' ');
    mvaddch(sy + 1, sx + 3, '\\');

    mvaddch(sy + 2, sx, '\\');
    mvaddch(sy + 2, sx + 1, '_');
    mvaddch(sy + 2, sx + 2, '_');
    mvaddch(sy + 2, sx + 3, '/');

    attroff(style); // Désactive le style après avoir dessiné l'hexagone pour éviter que les caractères suivants ne soient affectés par le même style. (gras, dim, etc.)
}

void DrawTopUi() { // Dessine la zone de l'interface utilisateur en haut de l'écran, en remplissant l'espace avec des espaces et en dessinant une bordure horizontale.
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

void draw_right_ui() { // Dessine la zone de l'interface utilisateur à droite de la carte, en remplissant l'espace avec des espaces et en dessinant une bordure verticale.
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
void DrawBottomUi() { // Dessine la zone de l'interface utilisateur en bas de l'écran, en remplissant l'espace avec des espaces et en dessinant une bordure horizontale.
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

void DrawMap(Terrain map[Hauteur][Largeur]) { // Dessine la carte à l'écran en fonction de la position de la caméra. Affiche uniquement les hexagones visibles dans la zone de la carte.
    int start_y = camera_y;
    int end_y = camera_y + camera_view_h + 1;
    if (end_y > Hauteur) end_y = Hauteur;

    for (int y = start_y; y < end_y; y++) {
        int start_x = camera_x;
        int end_x = camera_x + camera_view_w + 1;
        if (end_x > Largeur) end_x = Largeur;

        for (int x = start_x; x < end_x; x++) {
            int sx = HexaEcranX(x, y);
            int sy = HexaEcranY(y);

            if (sx < 0 || sy < UI_HEIGHT)
                continue;

            if (sx + HEX_W > MAP_WIDTH || sy + HEX_H > UI_HEIGHT + MAP_HEIGHT)
                continue;

            int style = terrain_style(map[y][x]);
            char glyph = terrain_glyph(map[y][x]);

            DrawHex(sx, sy, style, glyph);
        }
    }
}



void draw_cursor(int x, int y) { // Dessine un curseur à la position (x, y) sur la carte, en tenant compte de la position de la caméra. Le curseur est dessiné en rouge et en gras.
    int screen_x = HexaEcranX(x, y);
    int screen_y = HexaEcranY(y);

    if (screen_x < 0 || screen_x + HEX_W > MAP_WIDTH || screen_y < UI_HEIGHT || screen_y + HEX_H > UI_HEIGHT + MAP_HEIGHT)
        return;

    attron(COLOR_PAIR(COLOR_PAIR_CURSOR) | A_BOLD);
    mvaddch(screen_y + 1, screen_x + 1, 'x');
    attroff(COLOR_PAIR(COLOR_PAIR_CURSOR) | A_BOLD);
}