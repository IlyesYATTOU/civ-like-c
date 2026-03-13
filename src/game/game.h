#ifndef GAME_H
#define GAME_H

typedef struct Game {
    int tour; //numero du tour
    int status; //0: en cours, 1: victoire, 2: defaite
} Game; 

typedef struct Unit
{
    int id;
    int hp;
    int attack;
    int defense;
    int ally; // 0 ou 1

    int DefaultPM;
    int PM; // A chaque fin de tour, PM = DefaultPM
            // TODO
} Unit;

typedef struct Ville
{
    int id;
    int hp;
    int defense;

    int NourritureParTour;
    int NourritureTotale;
    
    int ProductionParTour; // TODO
    // Ici, il faut créer une structure de donnée capable de stocker un ID et un entier, et en faire une liste chainée
    // On peut ainsi stocker l'ensemble des points de production dépensés dans des constructions, voir docu

    int or;
    int science;

} Ville;
void game_init(Game* game);
void game_next_turn(Game* game);
void game_end(Game* game);

#endif