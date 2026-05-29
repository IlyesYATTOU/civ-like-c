#ifndef MAIN_H
#define MAIN_H

#include "../map.h"
#include "../game.h"
#include "../technologies.h"
#include "ui.h"

typedef enum {
    ETAT_MENU,
    ETAT_JEU,
    ETAT_PAUSE,
    ETAT_FIN
} Etat;

int main(int argc, char* argv[]);
void cleanup_game_state(Map* map, Game* game);
void new_game(Game *game, Map *map, int h, int l, int seed, Citymenu *citymenu, App *app);
#endif