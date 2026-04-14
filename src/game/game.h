#ifndef GAME_H
#define GAME_H

typedef struct Game {
    int tour; //numero du tour
    int status; //0: en cours, 1: victoire, 2: defaite
    int nb_ville;
    int science_totale;
    int or_total;
    Unit *units;
    Ville *ville;
    int nb_unit;
    int *tech_progress;
    int current_tech_id;
} Game; 

typedef struct Projet{
    int proj_id;
    int production_totale;
}Projet;

typedef struct Unit{
    int id;
    char name[32]; // Ajout du nom pour l'affichage
    int hp;
    int attack;
    int defense;
    int ally; // 0 ou 1
    int points;
    int max_points;
} Unit;

typedef struct Ville{
    char name[32];
    int food_tour;
    int food_total;
    int population;
    int production_tour;
    int science_tour;
    int or_tour;
    int id;
    int hp;
    int defense;
    Projet *projets;
    int current_projet;
} Ville;

typedef struct Game {
    int tour;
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

#endif
