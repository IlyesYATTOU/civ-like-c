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
    int** all_free_cases = get_all_free_case(map);
    int k = all_free_cases[0];
    int* random_case = all_free_cases[(rand()*k)/RAND_MAX];

    for (int i = 0; i<=k+1; i++)
    {
        free (all_free_cases[i]);
    }
    free(all_free_cases);
    return random_case;
}

void create_random_camp(Map* map, Game* game)
{
    int* random_case = get_random_free_case(map);
    create_camp(random_case[0], random_case[1], map, game);
    free(random_case);
}

void initialise_barbares(Map* map, int N, Game* game)
{
    for (int i = 0; i<N; i++)
    {
        create_random_camp(map, game);
    }
    game->nb_camp_en_vie = N;
    game ->nb_camp_rase = 0;
}   

void create_camp(int x, int y, Map* map, Game* game)
{
    Camp* camp = malloc(sizeof(Camp));
    camp->x = x;
    camp->y = y;
    map->cases[x][y].camp = camp;
    game->nb_camp_en_vie++;
}


void destroy_camp(int x, int y, Map* map, Game* game)
{
    free(map->cases[x][y].camp);
    game->nb_camp_rase ++;
    game->or_total+= 5*game->nb_camp_rase;
    game->nb_camp_en_vie = game->nb_camp_en_vie-1;
}

void dirige_barbare(int x_barbare, int y_barbare, Map* map, Game* game)
{
    (void)(x_barbare);
}

void fightclub(int x_attaquant, int y_attaquant, int x_defendant, int y_defendant, Map* map, Game* game)
{
    Unit* attaquant = map->cases[x_attaquant][y_attaquant].unit;
    if (map->cases[x_defendant][y_defendant].unit != NULL)
    {
        Unit* defendant = map->cases[x_defendant][y_defendant].unit;
        defendant->hp -= max(1, attaquant->attack - defendant->defense);
        attaquant->hp -= max(0, defendant->attack - attaquant->defense);
        if (attaquant->hp <=0)
        {
            free_unit(attaquant, map, game);
        }
        if (defendant->hp <= 0)
        {
            free_unit(defendant, map, game);
        }
    }
    else if (map->cases[x_defendant][y_defendant].ville != NULL)
    {
        Ville* defendant = map->cases[x_defendant][y_defendant].ville;
        defendant->hp -= max(1, attaquant->attack - defendant->defense);
        attaquant->hp -= max(0, defendant->attack - attaquant->defense);
        if (attaquant->hp <=0)
        {
            free_unit(attaquant, map, game);
        }
        if (defendant->hp <= 0)
        {
            city_destroy(game, map, defendant);
        }
    }
}

void action_barbares(Map* map, Game* game)
{
    (void)map;
}

void tour_barbares(Map* map, int N, Game* game)
{
    // Crée nouveau camps

    if (game->nb_camp_en_vie < N)
    {
        create_random_camp(map, game);
    }
    
    for (int y = 0; y < Hauteur; y++)
    {
        for (int x = 0; x<Largeur; x++)
        {
            if (map->cases[x][y].camp != NULL)
            {
                if (game->nb_barbares_en_vie < 3*N)
                {
                    create_barbare(map->cases[x][y].camp, map, game);
                }
            }
        }
    }

    // Déplace les barbares

    action_barbares(map, game);
}

void create_barbare(Camp* camp, Map* map, Game* game)
{
    unit_create(UNIT_GUERRIER, camp->x, camp->y, map, game);
    map->cases[camp->x][camp->y].unit->ally = 0;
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
