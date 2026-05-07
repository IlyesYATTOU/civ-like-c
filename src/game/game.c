#include <stdlib.h>
#include "game.h"
#include "deplacement.h"
#include <string.h>
#include "cities.h"
#include "map.h"

UnitData UNIT_DATA_DICT[NB_UNIT_TYPES];

void fillUnitData() {
    // ---- Colon ----
    UNIT_DATA_DICT[COLON].type = COLON;
    strcpy(UNIT_DATA_DICT[COLON].name, "Colon");
    UNIT_DATA_DICT[COLON].cost_prod = 50;
    UNIT_DATA_DICT[COLON].upkeep_gold = 0;
    UNIT_DATA_DICT[COLON].max_hp = 10;
    UNIT_DATA_DICT[COLON].attack = 0;
    UNIT_DATA_DICT[COLON].defense = 1;
    UNIT_DATA_DICT[COLON].pm = 2;
    UNIT_DATA_DICT[COLON].pm_max = 2;

    // ---- Guerrier ----
    UNIT_DATA_DICT[GUERRIER].type = GUERRIER;
    strcpy(UNIT_DATA_DICT[GUERRIER].name, "Guerrier");
    UNIT_DATA_DICT[GUERRIER].cost_prod = 40;
    UNIT_DATA_DICT[GUERRIER].upkeep_gold = 1;
    UNIT_DATA_DICT[GUERRIER].max_hp = 15;
    UNIT_DATA_DICT[GUERRIER].attack = 3;
    UNIT_DATA_DICT[GUERRIER].defense = 2;
    UNIT_DATA_DICT[GUERRIER].pm = 3;
    UNIT_DATA_DICT[GUERRIER].pm_max = 3;
}


void game_init(Game* game) {
    fillUnitData();
    game->tour = 1;
    game->status = 0; // en cours
    game->nb_ville = 0;
    game->nb_units = 0;
    game->science_totale = 0;
    game->or_total = 0;
    game->units = NULL;
    game->villes = NULL;
    game->nb_unit = 0;
    game->tech_progress = NULL;
    game->current_tech = NULL;
}

void game_end(Game* game) {
    game->status = 2; // defaite
}

void update_or(Game *game) {
    for(List* l = game->villes; l != NULL; l = l->next){
        Ville* ville = *(Ville**)l->data;
        game->or_total += ville->or_tour;
    }
}

void update_science(Game *game) {
    for(List* l = game->villes; l != NULL; l = l->next){
        Ville* ville = *(Ville**)l->data;
        game->science_totale += ville->science_tour;
    }
}
void destroy_ville(Ville *ville) {
    free(ville->projet);
    free(ville);
}

void update_population(Game *game) {
    for(List* l = game->villes; l != NULL; l = l->next){
        Ville* ville = *(Ville**)l->data;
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

int is_city_around(Map* map, int x, int y, int rayon)
{
    if (map->cases[x][y].ville != NULL)
    {
        return 1;
    }
    else if (rayon == -1)
    {
        return 0;
    }
    else
    {
        int voisins[6][2];
        GetVoisins(x, y, voisins);
        int sum = 0;
        for (int i = 0; i<6; i++)
        {
            sum = sum + is_city_around(map, voisins[i][0], voisins[i][1], rayon-1);
        }
        if (sum > 0)
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }
}

int is_free(Map* map, int x, int y)
{
    if (map->cases[x][y].TypeDeTerrain == Eau)
    {
        return 0;
    }
    else
    {

        return 1; // TODO
    }
}

int** get_all_free_case(Map* map)
{
    (void)map;
    int** result = malloc(sizeof(int*) * Hauteur * Largeur); // ça va être sale
    result[0] = malloc(sizeof(int)); // Taille du tableau
    for (int i = 0; i<Hauteur; i++)
    {
        for (int j = 0; j<Largeur; j++)
        {
            // TODO
        }
    }
    return result;
}



void game_next_turn(Game* game, Map* map) {
    if (game->status == 0) {
        game->tour++;
    // c'est ici qu'on changera le status si victoire ou defaite
    update_or(game);
    update_science(game);
    update_population(game);
    city_update_all_defenses(game);
    city_update_all_healths(game);
    city_update_all_populations(game, map);
    city_update_all_sizes(game, map);
    
    // Restaure les points de mouvement pour toutes les unités
    for (List* l = game->units; l != NULL; l = l->next) {
        Unit* unit = *(Unit**)l->data;
        unit->pm = UNIT_DATA_DICT[unit->type].pm_max;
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
