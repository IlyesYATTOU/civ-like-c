#include <stdlib.h>
#define Hauteur 10
#define Largeur 10

typedef enum Terrain {
    Plaine,
    Foret,
    Montagne,
    Eau,
    Desert,
    Toundra
} Terrain; 


typedef struct Tile {
    int terrain;
    int ressource;
    int unit; 
} Tile;

typedef struct Map {
    Tile tile[Hauteur][Largeur];
} Map;

void generate_map(Map *map);
void print_map(Map* map);