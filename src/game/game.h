<<<<<<< HEAD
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

#endif
=======
#ifndef GAME_H
#define GAME_H

typedef enum UnitType {
    COLON,
    GUERRIER,
    NB_UNIT_TYPES // Utile pour connaitre le nombre total d'unités
} UnitType;

typedef struct UnitData {
    UnitType type;
    char name[32];
    int cost_prod;
    int upkeep_gold;
    int max_hp;
    int attack;
    int defense;
    int move_points;
} UnitData;

extern UnitData UNIT_DATA_DICT[NB_UNIT_TYPES];

typedef struct Batiment{
    int bat_id;
    int production_totale;
}Batiment;

typedef struct Unit{
    int id;
    UnitType type;
    char name[32];
    int hp;
    int attack;
    int defense;
    int ally; // 0 ou 1
    int move_points; // Points de mouvement restants
    int x, y; // Position sur la carte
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
    Batiment *projets;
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
void fillUnitData();
void game_next_turn(Game* game);
void game_end(Game* game);
void update_or(Game *game);
void update_population(Game *game);
void update_science(Game *game);

#endif
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
