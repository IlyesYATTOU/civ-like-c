#include "game.h"
#include "map.h"

void game_init(Game* game) {
    game->tour = 1;
    game->status = 0; // en cours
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

void update_science(Game *game) {
    for (int i=0;i < game->nb_ville;i++) {
        game->science_totale += game->ville[i].science_tour;
    }
}

void update_population(Game *game) {
    for (int i=0;i < game->nb_ville;i++) {
        Ville *ville = &game->ville[i];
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

int is_city_around(Map* map, int x, int y, int rayon)
{
    if (map->Villes[x][y] != -1)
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
    if (map->TypeDeTerrain[x][y] == Eau)
    {
        return 0;
    }
    else if (is_city_around(map, x, y, 3) == 1)
    {
        return 0;
    }
    else if (map->Unites[x][y]!= -1)
    {
        return 0;
    }
    else 
    {
        return 1;
    }
}

int** get_all_free_case(Map* map)
{
    int result[Hauteur*Largeur][2];
    int size = 0;
    for (int i = 0; i<Hauteur; i++)
    {
        for (int j = 0; j<Largeur; j++)
        {
            if (is_free(map, j, i))
            {
                result[size][0] = j;
                result[size][1] = i;
                size++;
            }
        }
    }
    int real_result[size+1][2];
    real_result[0][0] = size;
    real_result[0][1] = -1;
    for (int i =0; i<size; i++)
    {
        real_result[i+1][0] = result[i][0];
        real_result[i+1][1] = result[i][1];
    }
    return real_result;
}

