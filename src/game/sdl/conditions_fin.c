#include "conditions_fin.h"
#include "../../ressources/list.h"
#include "../technologies.h"
#include "../cities.h"

int compter_techs_acquises(void) {
    int count = 0;
    for (int i = 0; i < NodeCount; i++) {
        if (nodes[i].tech->status == 0) count++;
    }
    return count;
}

int population_totale(Game* game) {
    int total = 0;
    for (List* l = game->villes; l != NULL; l = l->next) {
        Ville* v = *(Ville**)l->data;
        total += v->population;
    }
    return total;
}

int calculer_score(Game* game) {
    int techs = compter_techs_acquises();
    int pop = population_totale(game);
    int bonus_tours = (game->tour < TOURS_MAX) ? (TOURS_MAX - game->tour) * 10 : 0;
    return (techs * 100) + (pop * 20) + (game->nb_ville * 50) + bonus_tours;
}

void verifier_conditions_fin(Game* game) {
    if (game->status != 0) return; // déjà terminé

    // Victoire scientifique
    if (tech_victory()) {
        game->status = 1;
        return;
    }

    // Victoire territoriale
    if (game->nb_ville >= 10) {
        game->tours_villes++;
        if (game->tours_villes >= 5) {
            game->status = 1;
            return;
        }
    } else {
        game->tours_villes = 0;
    }

    // Défaite : plus de villes
    if (game->nb_ville == 0) {
        game->status = 2;
        return;
    }

    // Défaite : tours max atteint
    if (game->tour >= TOURS_MAX) {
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
