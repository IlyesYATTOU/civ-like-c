#ifndef GAME_H
#define GAME_H

typedef struct Batiment{
    int bat_id;
    int production_totale;
}Batiment;

typedef struct Unit{
    int id;
    int hp;
    int attack;
    int defense;
    int ally; // 0 ou 1
} Unit;

typedef struct Ville{
    int food_tour;
    int food_total;
    int population;
    int production_tour;
    int science_tour;
    int or_tour;
    int id;
    int hp;
    int defense;
    Batiment *projets;
} Ville;

typedef struct Game {
    int tour; //numero du tour
    int status; //0: en cours, 1: victoire, 2: defaite
    int nb_ville;
    int science_totale;
    int or_total;
    Unit *units;
    Ville *ville;
} Game; 

void game_init(Game* game);
void game_next_turn(Game* game);
void game_end(Game* game);
void update_or(Game *game);
void update_population(Game *game);
void update_science(Game *game);
int is_city_around(Map* map, int x, int y, int rayon);
int is_free(Map* map, int x, int y);

#endif
