#ifndef GAME_H
#define GAME_H

typedef struct Game {
    int tour; //numero du tour
    int status; //0: en cours, 1: victoire, 2: defaite
} Game; 

void game_init(Game* game);
void game_next_turn(Game* game);
void game_end(Game* game);

#endif