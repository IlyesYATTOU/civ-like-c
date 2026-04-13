#include <stdlib.h>
#include "game.h"
#include "cities.h"

void game_init(Game* game) {
    game->tour = 1;
    game->status = 0; // en cours
    game->nb_ville = 0;
    game->science_totale = 0;
    game->or_total = 0;
    game->units = NULL;
    game->villes = NULL;
}

void game_next_turn(Game* game) {
    if (game->status == 0) {
        game->tour++;
    // c'est ici qu'on changera le status si victoire ou defaite
    update_or(game);
    update_science(game);
    update_population(game);
    }
}

void game_end(Game* game) {
    game->status = 2; // defaite
}

void update_or(Game *game) {
    for(List* l = game->villes; l != NULL; l = l->next){
        Ville* ville = (Ville*)l->data;
        game->or_total += ville->or_tour;
    }
}

void update_science(Game *game) {
    for(List* l = game->villes; l != NULL; l = l->next){
        Ville* ville = (Ville*)l->data;
        game->science_totale += ville->science_tour;
    }
}

void update_population(Game *game) {
    for(List* l = game->villes; l != NULL; l = l->next){
        Ville* ville = (Ville*)l->data;
        ville->food_total += ville->food_tour;
        int croissance = 5*ville->population;
        int famine = -5*ville->population;
        if (ville->food_total>=croissance) {
            ville->population++; //A REVOIR
            ville->food_tour=0;
        }
        else if (ville->food_total<=famine) {
            if (ville->population>1) {
                ville->population--; //A REVOIR
                ville->food_tour=0;
            }
        }
    }
}
