#include <stdlib.h>
#include "barbares.h"
#include "technologies.h"

int is_city_around(Map* map, int x, int y, int rayon)
{
    int map_height = map_effective_height(map);
    int map_width = map_effective_width(map);
    if (x<0 || x >= map_width || y<0 || y>=map_height)
    {
        return 0;
    }
    if (map->cases[y][x].ville != NULL)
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
    if (map->cases[y][x].TypeDeTerrain == Eau)
    {
        return 0;
    }
    else
    {

        if (is_city_around(map, x, y, 3) == 1 || map->cases[y][x].unit != NULL || map->cases[y][x].camp != NULL)
        {
            return 0;
        }

        return 1;
    }
}

int** get_all_free_case(Map* map)
{

    int map_height = map_effective_height(map);
    int map_width = map_effective_width(map);
    int** result = malloc(sizeof(int*) * map_height * map_width); // ça va être sale
    result[0] = malloc(sizeof(int)); // Taille du tableau
    int k = 1;

    for (int i = 0; i<map_height; i++)
    {
        for (int j = 0; j<map_width; j++)
        {
            if (is_free(map, j, i))
            {
                result[k] = malloc(2*sizeof(int));
                result[k][0] = j;
                result[k][1] = i;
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

void dirige_barbare(Unit* barbare, Map* map, Game* game)
{
    Point* target = Find_target_barbare(game, barbare, map);
    MoveUnitToDestination(game, map, barbare, target->x, target->y);
    free(target);
}

int Max(int a, int b)
{
    if (a>b)
    {
        return a;
    }
    return b;
}

void action_barbares(Map* map, Game* game)
{
    for(List* l = game->units; l != NULL; l = l->next){
        Unit* unit = *(Unit**)l->data;
        if (unit->ally == 0)
        {
            /* Reset movement points for this barbarian at the start of its action */
            unit->pm = unit->pm_max;
            dirige_barbare(unit, map, game);
        }
    }
}

void tour_barbares(Map* map, int N, Game* game)
{
    // Crée nouveau camps

    if (game->nb_camp_en_vie < N)
    {
        create_random_camp(map, game);
    }
    
    int map_height = map_effective_height(map);
    int map_width = map_effective_width(map);

    for (int y = 0; y < map_height; y++)
    {
        for (int x = 0; x<map_width; x++)
        {
            if (map->cases[y][x].camp != NULL)
            {
                if (nombre_barbares_en_vie(game) < N)
                {
                    create_barbare(map->cases[y][x].camp, map, game);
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
    map->cases[camp->y][camp->x].unit->ally = 0;
    //map->cases[camp->y][camp->x].unit->pm = 3;
    //map->cases[camp->y][camp->x].unit->pm_max = 3;
    map->cases[camp->y][camp->x].unit->pm -= is_unlocked(equitation);
    map->cases[camp->y][camp->x].unit->pm_max -= is_unlocked(equitation);
}

Point* Find_target_barbare(Game* game, Unit* barbare, Map* map)
{
    int min_ville = 99999;
    Ville* ville_min = NULL;
    for(List* l = game->villes; l != NULL; l = l->next){
        Ville* city = *(Ville**)l->data;
        Noeux* node = AStar(map, barbare->x, barbare->y, city->x, city->y, 99999, 0);
        if (node != NULL)
        {
            if (min_ville >= node->g)
            {
                min_ville = node->g;
                ville_min = city;
            }
        }
    }

    int min_unit = 99999;
    Unit* unit_min = NULL;
    for(List* l = game->units; l != NULL; l = l->next){
        Unit* unit = *(Unit**)l->data;
        if (unit->ally == 1)
        {
            Noeux* node = AStar(map, barbare->x, barbare->y, unit->x, unit->y, 99999, 0);
            if (node != NULL && min_unit >= node->g)
            {
                min_unit = node->g;
                unit_min = unit;
            }    
        }
    }
    
    Point* point= malloc(sizeof(Point));
    if (min_ville == 99999 && min_unit == 99999){
        point->x = barbare->x;
        point->y = barbare->y;
    }
    else if (min_ville <= min_unit)
    {
        point->x = ville_min->x;
        point->y = ville_min->y;
    }
    else
    {
        point->x = unit_min->x;
        point->y = unit_min->y;
    }
    return point;
}

// Implémentations des fonctions manquantes

void create_camp(int x, int y, Map* map, Game* game){
    if (map == NULL || game == NULL) return;
    if (x < 0 || x >= map->largeur || y < 0 || y >= map->hauteur) return; // Parametres invalides
    if (map->cases[y][x].camp != NULL) return; // Case déjà occupée
    Camp* camp = malloc(sizeof(Camp));
    if (camp == NULL) return;
    
    camp->x = x;
    camp->y = y;
    map->cases[y][x].camp = camp;
    game->nb_camp_en_vie++;
}

void destroy_camp(int x, int y, Map* map, Game* game){
    if (map == NULL || game == NULL) return;
    if (x < 0 || x >= map->largeur || y < 0 || y >= map->hauteur) return; // Parametres invalides
    if (map->cases[y][x].camp == NULL) return; // Case non occupée
    free(map->cases[y][x].camp);
    map->cases[y][x].camp = NULL;
    game->nb_camp_en_vie--;
}

void fightclub(int x_attaquant, int y_attaquant, int x_defendant, int y_defendant, Map* map, Game* game){
    if(map == NULL || game == NULL || x_attaquant < 0 || x_attaquant >= map->largeur || y_attaquant < 0 || y_attaquant >= map->hauteur || x_defendant < 0 || x_defendant >= map->largeur || y_defendant < 0 || y_defendant >= map->hauteur) return;
    Unit* attacker = map->cases[y_attaquant][x_attaquant].unit;
    Unit* defender = map->cases[y_defendant][x_defendant].unit;
    Ville* city = map->cases[y_defendant][x_defendant].ville;
    int damage = 0;
    if (attacker == NULL) return;
    
    if (defender != NULL) {
        damage = attacker->attack - defender->defense;
        if (damage < 1) damage = 1;
        
        defender->hp -= damage;
        
        if (defender->hp <= 0) {
            free_unit(defender, map, game);
        }
    } else if (city != NULL && attacker->ally == 0) {
        damage = attacker->attack;
        if (damage < 1) damage = 1;
        
        city_attack(game, map, city, damage);
    }
}

int nombre_barbares_en_vie(Game* game) {
    int count = 0;
    for(List* l = game->units; l != NULL; l = l->next){
        Unit* unit = *(Unit**)l->data;
        if (unit->ally == 0) {
            count++;
        }
    }
    return count;
}