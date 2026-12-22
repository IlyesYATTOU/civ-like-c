#include "conditions_fin.h"
#include "../../ressources/list.h"
#include "../technologies.h"
#include "../cities.h"

void verifier_conditions_fin(Game* game) {
    if (game->status != 0) return; // déjà terminé

    // Victoire scientifique
    if (tech_victory()) {
        game->status = 1;
        return;
    }

    // Victoire territoriale
    if (number_of_cities(game) >= 10) {
        game->tours_villes++;
        if (game->tours_villes >= 5) {
            game->status = 1;
            return;
        }
    } else {
        game->tours_villes = 0;
    }

    // Défaite : plus de villes
    if (number_of_cities(game) == 0) {
        game->status = 2;
        return;
    }

    // Défaite : tours max atteint
    if (game->tour >= max_turn) {
        game->status = 2;
        return;
    }

    // Défaite : toutes productions nulles pendant 5 tours
    int toutes_nulles = 1;
    for (List* l = game->villes; l != NULL; l = l->next) {
        Ville* v = *(Ville**)l->data;
        if (v->production_tour > 0) {
            toutes_nulles = 0;
            break;
        }
    }
    if (toutes_nulles) {
        game->tours_prod_nulle++;
        if (game->tours_prod_nulle >= 5) {
            game->status = 2;
            return;
        }
    } else {
        game->tours_prod_nulle = 0;
    }
}
