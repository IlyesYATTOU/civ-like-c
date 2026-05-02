#include <stdlib.h>
#include "game.h"
#include "deplacement.h"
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
void destroy_ville(Ville *ville) {
    free(ville->projet);
    free(ville);
}

void update_population(Game *game) {
    for(List* l = game->villes; l != NULL; l = l->next){
        Ville* ville = (Ville*)l->data;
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

        if (is_city_around(map, x, y, 3) == 1 || map->cases[x][y].unit != NULL || map->cases[x][y].camp != NULL)
        {
            return 0;
        }

        return 1;
    }
}

int** get_all_free_case(Map* map)
{
    // (void)map; wtf is that
    int** result = malloc(sizeof(int*) * Hauteur * Largeur); // ça va être sale
    result[0] = malloc(sizeof(int)); // Taille du tableau
    int k = 1;

    for (int i = 0; i<Hauteur; i++)
    {
        for (int j = 0; j<Largeur; j++)
        {
            if (is_free(map, i, j))
            {
                result[k] = malloc(2*sizeof(int));
                result[k][0] = i;
                result[k][1] = j;
                k++;
            }
            
        }
    }

    int** result2 = malloc(sizeof(int*) * k+1);
    result2[0] = k-1;
    free(result[0]);
    for (int i = 1; i<=k; i++)
    {
        result2[i] = malloc(sizeof(int)*2);
        result2[i][0] = result[i][0];
        result2[i][1] = result[i][1];
        free(result[i]);
    }
    free(result);
    return result2;
}

int* get_random_free_case(Map* map)
{
    int** all_free_cases
}
void create_camp(int x, int y, Map* map)
{
    Camp* camp = malloc(sizeof(Camp));
    camp->x = x;
    camp->y = y;
    map->cases[x][y].camp = camp;
}

void destroy_camp(int x, int y, Map* map)
{
    free(map->cases[x][y].camp);
}

void tour_barbares(Map* map)
{
    (void)map;
}

void create_barbare(Camp* camp)
{
    (void)camp; //TO DO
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

void reset_unit_move(Game *game) {
    for (int i=0;i<game->nb_unit;i++) {
        game->units[i].points = game->units[i].max_points;
    }
}
