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

int is_free(Map* map, int x, int y)
{
    if (map->TypeDeTerrain[y][x] == Eau)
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
    int** result = malloc(sizeof(int) * Hauteur * Largeur); // ça va être sale
    result[0] = malloc(sizeof(int)); // Taille du tableau
    int indice = 1;
    for (int i = 0; i<Hauteur; i++)
    {
        for (int j = 0; j<Largeur; j++)
        {
            // TODO
        }
    }
    return result;
}

