#ifndef CITIES_H
#define CITIES_H
#include "game.h"


typedef struct Ville{
    int food_tour;
    int food_total;
    int population;
    int production_tour;
    int science_tour;
    int or_tour;
    int id; //utilisé pour déterminer quelle ville est la plus anciène
    int hp;
    int defense;
    int x; // Position x du centre de la ville sur la carte
    int y; // Position y du centre de la ville sur la carte
    int size; // Taille de la ville (nombre de cases qu'elle occupe)
    Batiment *projets;
} Ville;

int create_city(Game* game, Map* map, int x, int y);
Ville* get_city_by_position(Map* map, int x, int y);
#endif // CITIES_H
