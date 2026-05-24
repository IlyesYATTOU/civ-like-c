#include <ncurses.h>
#include "../render.h"
#include "camera.h"
#include <string.h>

int HEX_W = HEX_MIN_W;
int HEX_H = HEX_MIN_H;
int HEX_COL_STEP = 4;  // Odd-q: emboitement pour hex 5x3 (largeur-1)
int HEX_ROW_STEP = 2;  // Odd-q: emboitement pour hex 5x3 (hauteur-1)

int TECH_BOX_W = 44;
int TECH_BOX_H = 5;
int TECH_SPACING_X = 50;
int TECH_SPACING_Y = 7;

int MAP_WIDTH;
int MAP_HEIGHT;
int UI_WIDTH;
int UI_HEIGHT;
int UI_BOTTOM_HEIGHT;
int DetailUnit = 0; //par default la fenetre est fermee 

static const HexZoomProfile HEX_ZOOM_LEVELS[] = {
    {5, 3, 4, 2},
    {8, 5, 6, 4}
};

static const int HEX_ZOOM_LEVEL_COUNT = (int)(sizeof(HEX_ZOOM_LEVELS) / sizeof(HEX_ZOOM_LEVELS[0]));
static int zoom_level = -1;

static int clamp_int(int value, int min_value, int max_value) { // Fonction utilitaire pour limiter une valeur entière entre une valeur minimale et maximale.
    if (value < min_value) return min_value;
    if (value > max_value) return max_value;
    return value;
}

static int ComputeViewW(int odd_row_offset) { // Calcule le nombre de cases visibles horizontalement dans la zone de la carte en fonction de la largeur de la carte, de la largeur des hexagones et du décalage des lignes impaires.
    return (MAP_WIDTH - HEX_W - odd_row_offset) / HEX_COL_STEP + 1;
}

static int ComputeViewH(void) { //pareil en hauteur
    return (MAP_HEIGHT - HEX_H) / HEX_ROW_STEP + 1;
}

static int select_default_zoom_level(void) { // Sélectionne un niveau de zoom par défaut en fonction de la taille du terminal. Actuellement, il retourne simplement 0, mais on pourrait ajouter une logique pour choisir un niveau de zoom plus adapté à la taille du terminal.
    return 0;
}

static void apply_zoom_profile(int level) { // Applique les paramètres de zoom pour le niveau de zoom spécifié en mettant à jour les variables globales qui définissent la taille des hexagones et les pas entre eux.
    const HexZoomProfile profile = HEX_ZOOM_LEVELS[level];
    HEX_W = profile.w;
    HEX_H = profile.h;
    HEX_COL_STEP = profile.col_step;
    HEX_ROW_STEP = profile.row_step;
}

void ComputeLayout() { // Calcule les dimensions de la carte et de l'interface utilisateur en fonction de la taille du terminal, et initialise la caméra en conséquence.
    UI_HEIGHT = LINES * 0.05;
    UI_BOTTOM_HEIGHT = LINES * 0.1;
    UI_WIDTH = COLS * 0.10;

    if (UI_HEIGHT < 1) UI_HEIGHT = 1;
    if (UI_BOTTOM_HEIGHT < 1) UI_BOTTOM_HEIGHT = 1;

    MAP_WIDTH = COLS;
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
    if (view_w > MapRuntimeLargeur) view_w = MapRuntimeLargeur;
    if (view_h > MapRuntimeHauteur) view_h = MapRuntimeHauteur;

    CameraInit(view_w, view_h);
}

void AdjustHexZoom(int delta) { // Ajuste le niveau de zoom des hexagones en fonction du delta (positif pour zoomer, négatif pour dézoomer).
    int new_level = zoom_level + delta; // Calcule le nouveau niveau de zoom en ajoutant le delta au niveau actuel.
    zoom_level = new_level % HEX_ZOOM_LEVEL_COUNT; // Assure que le niveau de zoom reste dans les limites valides.
    ComputeLayout(); // Recalcule la disposition de l'interface utilisateur et de la carte en fonction du nouveau niveau de zoom.
    InitUI();
}

