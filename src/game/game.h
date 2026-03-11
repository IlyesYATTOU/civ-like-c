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
} Unit;

typedef struct Ville
{
    int id;
    int hp;
    int defense;
} Ville;
void game_init(Game* game);
void game_next_turn(Game* game);
void game_end(Game* game);

#endif