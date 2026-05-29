#ifndef MAIN_H
#define MAIN_H

#include "../../launch.h"

typedef enum {
    ETAT_MENU,
    ETAT_JEU
} Etat;

int run_sdl_game(const LaunchConfig* config);

#endif