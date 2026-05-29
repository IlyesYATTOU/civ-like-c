#ifndef MAIN_H
#define MAIN_H

#include "../map.h"
#include "../game.h"
#include "../technologies.h"

typedef enum {
    ETAT_MENU,
    ETAT_JEU,
    ETAT_PAUSE
} Etat;

int main(int argc, char* argv[]);
void cleanup_game_state(Map* map, Game* game, Tech* tech_root) ;
#endif