#include <SDL2/sdl.h>
#include "map.h"
#include "cities.h"
#include "unit.h"
#include "game.h"



void displayVille(int x, int y, Map* map, Game* game) {
    if (x < 0 || x >= Largeur || y < 0 || y >= Hauteur) return; // Coordonnées hors limites
    
    City* city = map->cases[y][x].ville;
    if (city == NULL) return; // Pas de ville à afficher