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

#define HEX_W 4 // Largeur d'un hexagone en caractères
#define HEX_H 3
#define HEX_COL_STEP 6 // Distance horizontale entre les centres de deux hexagones adjacents (inclut l'espacement entre les hexagones)
#define HEX_ROW_STEP 1 

extern int MAP_WIDTH; // Largeur de la zone de la carte en caractères
extern int MAP_HEIGHT; // Hauteur de la zone de la carte en caractères
extern int UI_WIDTH; // Largeur de la zone de l'interface utilisateur en caractères
extern int UI_HEIGHT; // Hauteur de la zone de l'interface utilisateur en caractères
extern int UI_BOTTOM_HEIGHT; // Hauteur de la zone de l'interface utilisateur en bas de l'écran en caractères

void ComputeLayout(); // Calcule les dimensions de la carte et de l'interface utilisateur en fonction de la taille du terminal, et initialise la caméra en conséquence.
void DrawMap(Terrain map[Hauteur][Largeur]); // Dessine la carte à l'écran en fonction de la position de la caméra. Affiche uniquement les hexagones visibles dans la zone de la carte.
void draw_cursor(int x, int y); // Dessine un curseur à la position (x, y) sur la carte, en tenant compte de la position de la caméra. Le curseur est dessiné en rouge et en gras.
void draw_background(); // Efface la zone de la carte en dessinant des espaces. Utile pour éviter les artefacts visuels lors du déplacement de la caméra.
void DrawCityUI(Map *map, int x, int y);
void draw_right_ui(); // Dessine la zone de l'interface utilisateur à droite de la carte, en remplissant l'espace avec des espaces et en dessinant une bordure verticale. Utile pour afficher des informations sur les unités, les villes, etc.
void DrawTopUi(); // Dessine la zone de l'interface utilisateur en haut de l'écran, en remplissant l'espace avec des espaces et en dessinant une bordure horizontale. Utile pour afficher des informations sur le joueur, les ressources, etc.
void DrawBottomUi();// Dessine la zone de l'interface utilisateur en bas de l'écran, en remplissant l'espace avec des espaces et en dessinant une bordure horizontale. Utile pour afficher des messages, des options, etc.

#endif

