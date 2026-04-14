#include "game.h"
#include "building.h"

void game_init(Game* game) {
    game->tour = 1;
    game->status = 0; // en cours
    building_table[BUILDING_BIBLI].prerequis = ecriture;
    building_table[BUILDING_MARCHE].prerequis = commerce;
    building_table[BUILDING_MURAILLE].prerequis = maconnerie;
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
    for (int i=0; i < game->nb_ville;i++) {
        game->or_total += game->ville[i].or_tour;
    }
}

void destroy_ville(Ville *ville) {
    free(ville->projets);
    free(ville);
}

void update_population(Game *game) {
    for (int i=0;i < game->nb_ville;i++) {
        Ville *ville = &game->ville[i];
        ville->food_total += ville->food_tour;
        int croissance = 20+10*ville->population;
        int famine = -5*ville->population;
        if (ville->food_total>=croissance) {
            ville->population+=(int)((ville->food_tour)*ville->population)/100;
            ville->food_tour=0;
        }
        else if (ville->food_total<=famine) {
            if (ville->population>1) {
                ville->population+=(int)((ville->food_tour)*ville->population)/100; //A REVOIR
            }
            else {
                destroy_ville(ville);
                return;
            }
            ville->food_tour=0;
        }
        ville->hp = 10*ville->population;
    }
}

void update_production_ville(Game *game) {
    for (int i=0; i<game->nb_ville;i++) {
        Ville *ville = &game->ville[i];
        if (ville->current_projet<0) {
            return;
        }
        int id = ville->current_projet;
        Projet *proj = &ville->projets[id];
        proj->production_totale += ville->production_tour;
        int cout = 100; /////A REVOOOIIIIRRRRR
        if (proj ->production_totale >= cout) {
            construction(game, proj->proj_id);
            proj->production_totale=0;
            ville -> current_projet =-1;
        }
    }
}

void update_science(Game *game) {
    for (int i=0;i < game->nb_ville;i++) {
        game->science_totale += game->ville[i].science_tour;
    }
    if (game->current_tech_id<0) {
        return;
    }
    int id = game->current_tech_id;
    int cout = 100; //A REVOIR!!!!!
    game->tech_progress[id] += game->science_totale;
    game->science_totale=0;
    if (game->tech_progress[id]>=cout) {
        int surplus = game->tech_progress[id] -cout;
        ///FONCTION POUR UNLOCK LA TECH???
        game->science_totale=surplus;
        game->tech_progress[id]=0;
        game->current_tech_id=-1;
    }
}

void reset_unit_move(Game *game) {
    for (int i=0;i<game->nb_unit;i++) {
        game->units[i].points = game->units[i].max_points;
    }
}
