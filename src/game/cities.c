#include <stdlib.h>
#include <stdio.h>

#include "../ressources/list.h"
#include "cities.h"
#include "map.h"
#include "game.h"
#include "deplacement.h"

static void free_voisins_array(int** array, int nb) {
    if (array == NULL) {
        return;
    }

    for (int i = 0; i < nb; i++) {
        free(array[i]);
    }
    free(array);
}

int** create_voisins_array(int x, int y) {
    int** array = malloc(6 * sizeof(int*));
    for (int i = 0; i < 6; i++) {
        array[i] = malloc(2 * sizeof(int));
    }
    int VoisinPaire[6][2] = {{-1,0},{-1,-1},{0,1},{1,0},{0,-1},{1,-1}};
    int VoisinImpaire[6][2] = {{-1,0},{-1,1},{0,1},{1,0},{0,-1},{1,1}};

    for (int i = 0; i < 6; i++) {
        if (x % 2 == 0) {
            array[i][0] = x + VoisinPaire[i][0];
            array[i][1] = y + VoisinPaire[i][1];
        } else {
            array[i][0] = x + VoisinImpaire[i][0];
            array[i][1] = y + VoisinImpaire[i][1];
        }
    }
    return array;
}

int** create_voisins_array2(int x, int y) {
    int** array = malloc(12 * sizeof(int*));
    for (int i = 0; i < 12; i++) {
        array[i] = malloc(2 * sizeof(int));
    }
    int VoisinPaire2[12][2] = {{0,-2},{1,-2},{2,-1},{2,0},{2,1},{1,2},{0,2},{-1,2},{-2,1},{-2,0},{-2,-1},{-1,-2}};
    int VoisinImpaire2[12][2] = {{0,-2},{1,-1},{2,0},{1,1},{0,2},{-1,1},{-2,0},{-1,-1},{0,-2},{1,-2},{2,-1},{1,0}};

    for (int i = 0; i < 12; i++) {
        if (x % 2 == 0) {
            array[i][0] = x + VoisinPaire2[i][0];
            array[i][1] = y + VoisinPaire2[i][1];
        } else {
            array[i][0] = x + VoisinImpaire2[i][0];
            array[i][1] = y + VoisinImpaire2[i][1];
        }
    }
    return array;
}

int city_create(Game* game, Map* map, int x, int y) {
    if (map->Villes[x][y] != NULL) {
        return 0; // Il y a déjà une ville à cette position
    }
    Unit* unit = map->Unites[x][y];
    if (unit == NULL || unit->ally == 0 || unit->type != Colon) {
        return 0; // Il n'y a pas de colon alliée à cette position
    }
    Ville* new_city = malloc(sizeof(Ville));
    new_city->x = x;
    new_city->y = y;
    new_city->food_tour = 0;
    new_city->food_total = 0;
    new_city->population = 1;
    new_city->production_tour = 0;
    new_city->science_tour = 0;
    new_city->or_tour = 0;
    new_city->id = game->nb_ville; // L'id de la ville est basé sur le nombre de villes existantes
    new_city->hp = 100; // Valeur d'HP initiale pour une ville
    new_city->defense = 10; // Valeur de défense initiale pour une ville
    new_city->size = 1; // Taille initiale d'une ville
    new_city->projets = NULL; // Pas de projets au moment de la création
    game->villes = create_list(game->villes, &new_city, sizeof(Ville*));
    game->nb_ville++;
    map->Villes[x][y] = new_city; // Place la ville sur la carte
    map->Unites[x][y] = NULL; // Assure qu'il n'y a pas d'unité sur la case de la ville
    return 1; // Succès de la création de la ville
}

int city_is_older(Ville* city1, Ville* city2, Game* game) {
    (void)game;
    if (city1 == NULL || city2 == NULL) {
        return 0; // Si l'une des villes est nulle, on ne peut pas les comparer
    }
    return city1->id < city2->id; // Une ville est plus ancienne si son id de création est plus petit
}

Ville* city_get_by_position(Map* map, int x, int y) {
    Ville* city = map->Villes[x][y];
    return city;
}

void city_destroy(Game* game, Map* map, Ville* city) {
    if (city == NULL) return;
    int** voisins = create_voisins_array(city->x, city->y);
    int** voisins2 = create_voisins_array2(city->x, city->y);
    city_remove_multiple_tiles(city,  map, 6, voisins); // Retire les cases entourant la ville de la ville
    city_remove_multiple_tiles(city, map, 12, voisins2); // Retire les cases entourant les cases entourant la ville de la ville
    city_remove_tile(city, city->x, city->y, map); //retire la ville de sa propre case
    free(city->projets); // Libère la mémoire allouée pour les projets de la ville
    remove_from_list(game->villes, city, sizeof(Ville*)); // Retire la ville de la liste des villes du jeu
    free(city); // Libère la mémoire allouée pour la ville elle-même
    free_voisins_array(voisins, 6);
    free_voisins_array(voisins2, 12);

}

int number_of_cities(Game* game) {
    return get_list_size(game->villes); // Retourne le nombre de villes en utilisant la fonction get_list_size sur la liste chainée
}

int city_exists(Map* map, int x, int y) {
    return map->Villes[x][y] != NULL;
}

int city_is_destroyed(Ville* city) {
    return city->hp <= 0 || city->population <= 0;
}

void city_attack(Game* game, Map* map, Ville* city, int damage) {
    city->hp -= damage;
    if (city_is_destroyed(city)) {
        city_destroy(game, map, city);
    }
}

void city_add_tile(Ville* city, int x, int y, Map* map, Game* game) {
    if(city == NULL) return; // La ville n'existe pas
    if(x < 0 || x >= Hauteur || y < 0 || y >= Largeur) return; // La position est hors de la carte
    Ville* current_city = map->Villes[x][y];
    if (current_city == city) return; // La case appartient déjà à cette ville
    if (current_city != NULL) {
        if (distanceHexa(city->x, city->y, x, y) < distanceHexa(current_city->x, current_city->y, x, y) || city_is_older(city, current_city, game)) {
            city_remove_tile(current_city, x, y, map); // Retire la ville actuelle de la case
        }
        else {
            return; // La ville actuelle est plus proche de cette case que la ville que nous essayons d'ajouter
        }
    }
    map->Villes[x][y] = city; // Associe la ville à la nouvelle case
    switch (map->TypeDeTerrain[x][y]) {
    case Plaine:
        city->production_tour += 1;
        city->food_tour += 2;
        break;
    case Foret:
        city->production_tour += 2;
        city->food_tour += 1;
        break;
    case Montagne:
        city->production_tour += 3;
        city->science_tour += 1;
        break;
    case Desert:
        city->or_tour += 1;
        break;
    case Toundra:
        city->food_tour += 1;
        city->production_tour += 1;
        break;
    case Eau:
        city->food_tour += 1;
        city->or_tour += 1;
        break;
    default:
        break;
    }
}

void city_add_multiple_tiles(Ville* city, Map* map, int nb, int **voisins, Game* game) {
    for (int i = 0; i < nb; i++) {
        int x = voisins[i][0];
        int y = voisins[i][1];
        city_add_tile(city, x, y, map, game); // Ajoute les cases entourant la ville à la ville
    }
}

void city_remove_tile(Ville* city, int x, int y, Map* map) {
    if (city == NULL) return; // La ville n'existe pas
    if (x < 0 || x >= Hauteur || y < 0 || y >= Largeur) return; // La position est hors de la carte
    if (map->Villes[x][y] == NULL) return; // Il n'y a pas de ville à cette position
    map->Villes[x][y] = NULL; // Désassocie la ville et la case
    switch (map->TypeDeTerrain[x][y]) {
    case Plaine:
        city->production_tour -= 1;
        city->food_tour -= 2;
        break;
    case Foret:
        city->production_tour -= 2;
        city->food_tour -= 1;
        break;
    case Montagne:
        city->production_tour -= 3;
        city->science_tour -= 1;
        break;
    case Desert:
        city->or_tour -= 1;
        break;
    case Toundra:
        city->food_tour -= 1;
        city->production_tour -= 1;
        break;
    case Eau:
        city->food_tour -= 1;
        city->or_tour -= 1;
        break;
    default:
        break;
    }
}

void city_remove_multiple_tiles(Ville* city, Map* map, int nb, int **voisins) {
    for (int i = 0; i < nb; i++) {
        int x = voisins[i][0];
        int y = voisins[i][1];
        city_remove_tile(city, x, y, map); // Retire les cases entourant la ville de la ville
    }
}

void city_update_size(Ville* city, Map* map, Game* game) {
    int size = city->size;
    int pop = city->population;
    int** voisins = create_voisins_array(city->x, city->y); //récupère les cases entourant la ville

    int** voisins2 = create_voisins_array2(city->x, city->y); //récupère les cases entourant les cases entourant la ville
    if(pop < 10){
        if(size == 2){
            city_remove_multiple_tiles(city, map, 6, voisins); // Retire les cases entourant la ville de la ville       
        }
        else if (size == 3){
            city_remove_multiple_tiles(city, map, 6, voisins); // Retire les cases entourant la ville de la ville
            city_remove_multiple_tiles(city, map, 12, voisins2); // Retire les cases entourant les cases entourant la ville de la ville
        }
        city->size = 1;
    }
    else if (pop >= 10 && pop <= 25){
        if (size == 1) {
            city_add_multiple_tiles(city, map, 6, voisins, game); // Ajoute les cases entourant la ville à la ville
        }
        else if(size == 3){
            city_remove_multiple_tiles(city, map, 12, voisins2); // Retire les cases entourant les cases entourant la ville de la ville
        }
        city->size = 2;
    }
    else if (pop > 25){
        if(size == 1){
            city_add_multiple_tiles(city, map, 6, voisins, game); // Ajoute les cases entourant la ville à la ville
            city_add_multiple_tiles(city, map, 12, voisins2, game); // Ajoute les cases entourant les cases entourant la ville à la ville
        }
        else if(size == 2){
            city_add_multiple_tiles(city, map, 12, voisins2, game); // Ajoute les cases entourant les cases entourant la ville à la ville
        }
        city->size = 3;
    }
    free_voisins_array(voisins, 6); // Libère la mémoire allouée pour les voisins
    free_voisins_array(voisins2, 12); // Libère la mémoire allouée pour les voisins2
}

void city_update_all_sizes(Game* game, Map* map) {
    for(List* l = game->villes; l != NULL; l = l->next){
        Ville* city = (Ville*)l->data;
        city_update_size(city, map, game);
    }
}

void city_update_population(Game* game, Map* map, Ville* city) {
    city->food_total += city->food_tour - 2*city->population; //la nourriture nécessaire pour nourrir la population est de 2 par habitant
    int croissance = 20 + 10*city->population;
    if(city->food_total >= croissance) {
        city->population++;
        city->food_total = 0;
    }
    else if (city->food_total <= 0) {
        if (city->population > 1) {
            city->population--;
        }
        else {
            city_destroy(game, map, city); // La ville est détruite si la population tombe à 0
        }
    }
}

void city_update_all_populations(Game* game, Map* map) {
    for(List* l = game->villes; l != NULL; l = l->next){
        Ville* city = (Ville*)l->data;
        city_update_population(game, map, city);
    }
}
