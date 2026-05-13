#include <stdlib.h>
#include "barbares.h"

int is_city_around(Map* map, int x, int y, int rayon)
{
    if (x<0 || x >= Largeur || y<0 || y>=Hauteur)
    {
        return 0;
    }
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

    int** result2 = malloc(sizeof(int*) * (k+1));
    result2[0] = malloc(sizeof(int));
    result2[0][0] = k-1;
    free(result[0]);
    for (int i = 1; i<k; i++)
    {
        result2[i] = malloc(sizeof(int)*2);
        result2[i][0] = result[i][0];
        result2[i][1] = result[i][1];
        free(result[i]);
    }
    free(result);
    return result2;
}

void free_result_from_previous_function_lol(int** tabl)
{
    int k = tabl[0][0];
    for (int i = 0; i<=k; i++)
    {
        free (tabl[i]);
    }
    free(tabl);
}

int* get_random_free_case(Map* map)
{
    int* random_case = malloc(sizeof(int)*2);
    int** all_free_cases = get_all_free_case(map);
    int k = all_free_cases[0][0];
    int index =  1 + rand() % k-1;    
    random_case[0] = all_free_cases[index][0];
    random_case[1] = all_free_cases[index][1];
    free_result_from_previous_function_lol(all_free_cases);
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
    (void)y_barbare;
    (void)map;
    (void)game;
}

int Max(int a, int b) {
    if (a>b)
    {
        return a;
    }
    return b;
}

// Polyvalent combat function: handles both unit-vs-unit and unit-vs-city
void fightclub(int x_attaquant, int y_attaquant, int x_defendant, int y_defendant, Map* map, Game* game)
{
    if (x_attaquant < 0 || x_attaquant >= Largeur || y_attaquant < 0 || y_attaquant >= Hauteur ||
        x_defendant < 0 || x_defendant >= Largeur || y_defendant < 0 || y_defendant >= Hauteur ||
        map == NULL || game == NULL) {
        return;
    }

    Unit* attacker = map->cases[y_attaquant][x_attaquant].unit;
    if (attacker == NULL) return;

    // Check if defending target is a unit
    Unit* defender_unit = map->cases[y_defendant][x_defendant].unit;
    if (defender_unit != NULL) {
        // Unit vs Unit combat
        defender_unit->hp -= Max(1, attacker->attack - defender_unit->defense);
        attacker->hp -= Max(0, defender_unit->attack - attacker->defense);
        
        if (attacker->hp <= 0) {
            free_unit(attacker, map, game);
        }
        if (defender_unit->hp <= 0) {
            free_unit(defender_unit, map, game);
        }
        return;
    }

    // Check if defending target is a city
    Ville* defender_city = map->cases[y_defendant][x_defendant].ville;
    if (defender_city != NULL) {
        // Unit vs City combat
        defender_city->hp -= Max(1, attacker->attack - defender_city->defense);
        attacker->hp -= Max(0, defender_city->defense - attacker->defense);
        
        if (attacker->hp <= 0) {
            free_unit(attacker, map, game);
        }
        if (defender_city->hp <= 0) {
            city_destroy(game, map, defender_city);
        }
    }
}

void action_barbares(Map* map, Game* game)
{
    (void)map;
    (void)game;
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
    unit_create(GUERRIER, camp->x, camp->y, map, game);
    map->cases[camp->x][camp->y].unit->ally = 0;
}
