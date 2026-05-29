#ifndef MAIN_H
#define MAIN_H

#include "../../launch.h"
#include "main.h"
#include "initSDL.h"
#include "../map.h"
#include "../game.h"
#include "ui.h"
typedef enum {
    ETAT_MENU,
    ETAT_JEU,
    ETAT_PAUSE,
    ETAT_FIN
} Etat;

int run_sdl_game(const LaunchConfig* config);
void new_game(Game *game, Map *map, int h, int l, int seed, Citymenu *citymenu, App *app);
int main(int argc, char* argv[]);
#endif