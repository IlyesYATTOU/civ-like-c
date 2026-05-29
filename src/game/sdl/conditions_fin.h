#ifndef CONDITIONS_FIN_H
#define CONDITIONS_FIN_H
#include "../game.h"
#include "../technologies.h"

#define TOURS_MAX 200

int compter_techs_acquises(void);
int population_totale(Game *game);
int verifier_conditions_fin(Game *game);

#endif