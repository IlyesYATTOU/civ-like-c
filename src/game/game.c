<<<<<<< HEAD
#include "game.h"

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
=======
#include "game.h"
#include "map.h"
#include "deplacement.h"
#include <string.h>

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
    UNIT_DATA_DICT[COLON].move_points = 2;

    // ---- Guerrier ----
    UNIT_DATA_DICT[GUERRIER].type = GUERRIER;
    strcpy(UNIT_DATA_DICT[GUERRIER].name, "Guerrier");
    UNIT_DATA_DICT[GUERRIER].cost_prod = 40;
    UNIT_DATA_DICT[GUERRIER].upkeep_gold = 1;
    UNIT_DATA_DICT[GUERRIER].max_hp = 15;
    UNIT_DATA_DICT[GUERRIER].attack = 3;
    UNIT_DATA_DICT[GUERRIER].defense = 2;
    UNIT_DATA_DICT[GUERRIER].move_points = 3;
}

void game_init(Game* game) {
    fillUnitData();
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

>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
