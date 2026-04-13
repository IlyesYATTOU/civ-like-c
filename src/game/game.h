#ifndef GAME_H
#define GAME_H
#include "../ressources/list.h"

typedef struct Batiment{
    int bat_id;
    int production_totale;
}Batiment;

typedef enum _Type_unit {
    Colon,
    Guerrier
} Type_unit;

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
    int size; // Taille de la ville
    Batiment *projets;
} Ville;
typedef struct Unit{
    Type_unit type;
    int x; // Position x de l'unité sur la carte
    int y; // Position y de l'unité sur la carte
    int id;
    int hp;
    int attack;
    int defense;
    int ally; // 0 ou 1
} Unit;

typedef struct Game {
    int tour; //numero du tour
    int status; //0: en cours, 1: victoire, 2: defaite
    int nb_ville;
    int science_totale;
    int or_total;
    Unit** units;
    List* villes;
} Game; 

void game_init(Game* game);
void game_next_turn(Game* game);
void game_end(Game* game);
void update_or(Game *game);
void update_population(Game *game);
void update_science(Game *game);

#endif
