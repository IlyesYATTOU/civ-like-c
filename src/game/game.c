#include <stdlib.h>
#include "game.h"
#include "deplacement.h"
#include "cities.h"
#include "map.h"
#include "unit.h"
#include "barbares.h"

int max_turn = 200;
int max_barbarians = 3;

void game_init(Game* game) {
    game->tour = 1;
    game->status = 0; // en cours
    game->nb_ville = 0;
    game->nb_units = 0;
    game->science_totale = 0;
    game->or_total = 10;
    game->units = NULL;
    game->villes = NULL;
    game->nb_unit = 0;
    game->tech_progress = NULL;
    game->current_tech = NULL;
    game->tours_villes=0;
    game->tours_prod_nulle=0;
    game->nb_camp_en_vie = 0;
    game->nb_camp_rase = 0;
    game->nb_barbares_en_vie = 0;
}

void game_clear(Game* game, Map* map) {
    while (game->units != NULL) {
        free_unit(*(Unit**)game->units->data, map, game);
    }
    while (game->villes != NULL) {
        city_destroy(game, map, *(Ville**)game->villes->data);
    }
    free_map_contents(map);
}

void update_or(Game *game) {
    if(game == NULL ) return;
    for(List* l = game->villes; l != NULL; l = l->next){
        Ville* ville = *(Ville**)l->data;
        game->or_total += ville->or_tour;
    }
}

void update_science(Game *game) {
    if(game == NULL || game->villes == NULL || game->current_tech == NULL) return;
    for(List* l = game->villes; l != NULL; l = l->next){
        Ville* ville = *(Ville**)l->data;
        game->science_totale += ville->science_tour*(1+0.1*is_unlocked(ecriture)); // La technologie d'écriture augmente la science produite de 10%
    }
}
void game_next_turn(Game* game, Map* map) {
    if (game->status != 0) return; // La partie est terminée

    game->tour++;
    tour_barbares(map, max_barbarians, game);
    update_or(game);
    update_science(game);
    city_update_all_productions(game, map);
    city_update_all_populations(game, map);
    city_update_all_defenses(game);
    city_update_all_healths(game);
    city_update_all_sizes(game, map);
    unlock_current_tech(game);
    // Restaure les points de mouvement pour toutes les unités
    for (List* l = game->units; l != NULL; l = l->next) {
        Unit* unit = *(Unit**)l->data;
        unit->pm = unit->pm_max;
    }
}

int score(Game* game) {
    int score = 0;
    for(List* l = game->villes; l != NULL; l = l->next){
        Ville* ville = *(Ville**)l->data;
        score += ville->population*20 + 50;
    }
    score += 9 - to_unlock;
    score += max_turn - game->tour;
    return score;
}
