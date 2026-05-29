#ifndef RENDER_H
#define RENDER_H

#include <ncurses.h>

#include "../map.h"
#include "../technologies.h"
#include "../game.h"

#define COLOR_PAIR_PLAINE   1 // Définit les numéros de paires de couleurs pour chaque type de terrain et le curseur. Ces constantes sont utilisées pour associer les types de terrain à des styles de dessin spécifiques dans ncurses.
#define COLOR_PAIR_FORET    2
#define COLOR_PAIR_MONTAGNE 3
#define COLOR_PAIR_EAU      4
#define COLOR_PAIR_DESERT   5
#define COLOR_PAIR_TOUNDRA  6
#define COLOR_PAIR_CURSOR   7
#define COLOR_PAIR_UNIT_ALLY 8
#define COLOR_PAIR_UNIT_BARBARIAN 9
#define COLOR_PAIR_CITY_OUTLINE 10
#define COLOR_PAIR_CAMP 14

#define HEX_MIN_W 4
#define HEX_MIN_H 3

#define TECH_TREE_INFO_WIDTH 60
#define TECH_TREE_MARGIN_X 1
#define TECH_TREE_MARGIN_Y 1

#define TECH_PAIR_UNLOCKED 10
#define TECH_PAIR_AVAILABLE 11
#define TECH_PAIR_LOCKED 12
#define TECH_PAIR_CURRENT 13

typedef struct _HexZoomProfile {
    int w;
    int h;
    int col_step;
    int row_step;
} HexZoomProfile;

extern int HEX_W; // Largeur dynamique d'un hexagone en caractères
extern int HEX_H; // Hauteur dynamique d'un hexagone en caractères
extern int HEX_COL_STEP; // Pas horizontal entre deux hexagones
extern int HEX_ROW_STEP; // Pas vertical entre deux hexagones

extern int TECH_BOX_W;
extern int TECH_BOX_H;
extern int TECH_SPACING_X;
extern int TECH_SPACING_Y;

extern int MAP_WIDTH; // Largeur de la zone de la carte en caractères
extern int MAP_HEIGHT; // Hauteur de la zone de la carte en caractères
extern int UI_WIDTH; // Largeur de la zone de l'interface utilisateur en caractères
extern int UI_HEIGHT; // Hauteur de la zone de l'interface utilisateur en caractères
extern int UI_BOTTOM_HEIGHT; // Hauteur de la zone de l'interface utilisateur en bas de l'écran en caractères
extern int DetailUnit; // Niveau de détail pour l'affichage des unités (0 = pas ouvert, 1 = ouvert)

extern WINDOW* map_win;
extern WINDOW* unit_win;
extern WINDOW* top_ui;
extern WINDOW* right_ui;
extern WINDOW* bottom_ui;
extern WINDOW* tech_tree;
extern WINDOW* city_win;
extern WINDOW* createunit_win;
extern WINDOW* WinorLoseScreen;

void ComputeLayout(); // Calcule les dimensions de la carte et de l'interface utilisateur en fonction de la taille du terminal, et initialise la caméra en conséquence.
void DrawMap(Map *map); // Dessine la carte à l'écran en fonction de la position de la caméra. Affiche uniquement les hexagones visibles dans la zone de la carte.
void draw_cursor(int x, int y, Terrain t, Terrain t_above, bool has_above, Map* map); // Dessine un curseur à la position (x, y) sur la carte, en redessinant la case sélectionnée en surbrillance.
void DrawBackground(); // Efface la zone de la carte en dessinant des espaces. Utile pour éviter les artefacts visuels lors du déplacement de la caméra.
void DrawCityUi(int x, int y, Map* map);
void DrawCityOutline(Map* map); // Dessine un contour coloré autour des tuiles appartenant à une ville visible.
void DrawUnitUI(int x, int y, Map* map); // Dessine une interface utilisateur spécifique pour une unité à la position (x, y) sur la carte. Affiche des informations sur l'unité, ses points de vie, etc.
void DrawUnitCreationMenu(void);
void DrawBuildingMenu(void);
void DrawRightUi(); // Dessine la zone de l'interface utilisateur à droite de la carte, en remplissant l'espace avec des espaces et en dessinant une bordure verticale. Utile pour afficher des informations sur les unités, les villes, etc.
void DrawTopUi(Game* game); // Dessine la zone de l'interface utilisateur en haut de l'écran, en remplissant l'espace avec des espaces et en dessinant une bordure horizontale. Utile pour afficher des informations sur le joueur, les ressources, etc.
void DrawBottomUi();// Dessine la zone de l'interface utilisateur en bas de l'écran, en remplissant l'espace avec des espaces et en dessinant une bordure horizontale. Utile pour afficher des messages, des options, etc.
void SetBottomMessage(const char* msg, int timer_duration); // Définit un message temporaire à afficher dans l'UI du bas
void InitUI();
void AdjustHexZoom(int delta); // Ajuste le zoom des hexagones (+ pour zoomer, - pour dezoomer) puis recalcule le layout.
void DrawTechTree(int cameraxTech, int camerayTech, Game* game, Tech* current_tech); // Dessine la fenêtre de l'arbre technologique. Affiche les technologies disponibles, leurs coûts, etc.
// void DrawTechLink(WINDOW *win, TechNode *parent, int cameraxTech, int camerayTech); // Dessine les liens entre les technologies dans l'arbre technologique.
void DrawTechInfoInSameWin(WINDOW *win, TechNode* selected, int startX, Game* game); // Dessine les informations détaillées d'une technologie sélectionnée dans la même fenêtre que l'arbre technologique, à une position fixe à droite de la partie réservée à l'affichage de l'arbre.
int ConfirmMenu(WINDOW* win, const char* message); // Affiche un message de confirmation dans une fenêtre modale et attend que l'utilisateur appuie sur une touche pour continuer. Retourne 1 si confirmé, 0 sinon.

typedef struct {
    const char* small_top;
    const char* small_bot;
    const char* large_r1;
    const char* large_r2;
    const char* large_r3;
    const char* large_r4;
} TerrainPatterns;

typedef enum {
    NewGame,
    LoadGame,
    Options,
    Exit
} MenuChoice;


int terrain_style(Terrain t);
TerrainPatterns get_terrain_patterns(Terrain t);
int HexaEcranX(int map_x);
int HexaEcranY(int map_x, int map_y);
void DrawHex(int sx, int sy, int style, Terrain t, int border_color, Terrain t_above, bool has_above, Map* map, int map_x, int map_y);
void DrawMoveOverlay(int x, int y, int xvoulu, int yvoulu, Map* map);
MenuChoice RenderMenuDemarrage(); // Affiche le menu de démarrage du jeu et retourne le choix de l'utilisateur (Nouvelle partie, Charger partie, Options, Quitter)
#endif

