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
    Batiment *projets;
} Ville;

void create_city(Game* game, Unit* colon);




#endif // CITIES_H
