#include <stdlib.h>
#include "game.h"
#include "deplacement.h"
#include <string.h>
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
}

void game_end(Game* game) {
    game->status = 2; // defaite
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
void destroy_ville(Ville *ville) {
    free(ville->projet);
    free(ville);
}

void update_population(Game *game) {
    if(game == NULL ) return;
    for(List* l = game->villes; l != NULL; l = l->next){
        Ville* ville = *(Ville**)l->data;
        ville->food_total += ville->food_tour;
        int croissance = 20+10*ville->population;
        int famine = -5*ville->population;
        if (ville->food_total>=croissance) {
            ville->population+=(int)((ville->food_tour)*ville->population)/100;
            ville->food_total=0;
        }
        else if (ville->food_total<=famine) {
            if (ville->population>1) {
                ville->population+=(int)((ville->food_tour)*ville->population)/100; //A REVOIR
            }
            else {
                destroy_ville(ville);
                return;
            }
            ville->food_total=0;
        }
        ville->hp = 10*ville->population;
    }
}

// void update_production_ville(Game *game) {
//     for (int i=0; i<game->nb_ville;i++) {
//         Ville *ville = &game->ville[i];
//         if (ville->current_projet<0) {
//             return;
//         }
//         int id = ville->current_projet;
//         Projet *proj = &ville->projets[id];
//         proj->production_totale += ville->production_tour;
//         int cout = 100; /////A REVOOOIIIIRRRRR
//         if (proj ->production_totale >= cout) {
//             //construction(game, proj->proj_id);
//             proj->production_totale=0;
//             ville -> current_projet =-1;
//         }
//     }
// }



void game_next_turn(Game* game, Map* map) {
    if (game->status == 0) {
        game->tour++;
    // c'est ici qu'on changera le status si victoire ou defaite
        
    tour_barbares(map, max_barbarians, game);
    update_or(game);
    //update_gold(game, map);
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
        unit->pm = unit_table[unit->type].pm_max;
    }
    }
}

// void update_science(Game *game) {
//     for (int i=0;i < game->nb_ville;i++) {
//         game->science_totale += game->ville[i].science_tour;
//     }
//     if (game->current_tech_id<0) {
//         return;
//     }
//     int id = game->current_tech_id;
//     int cout = 100; //A REVOIR!!!!!
//     game->tech_progress[id] += game->science_totale;
//     game->science_totale=0;
//     if (game->tech_progress[id]>=cout) {
//         int surplus = game->tech_progress[id] -cout;
//         ///FONCTION POUR UNLOCK LA TECH???
//         game->science_totale=surplus;
//         game->tech_progress[id]=0;
//         game->current_tech_id=-1;
//     }
// }

//void reset_unit_move(Game *game) {
//    for (int i=0;i<game->nb_unit;i++) {
//        game->units[i].points = game->units[i].max_points;
//    }
//}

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