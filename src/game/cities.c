#include <stdlib.h>
#include <stdio.h>

#include "cities.h"
#include "map.h"
#include "game.h"
#include "deplacement.h"

int create_city(Game* game, Map* map, int x, int y) {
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
    new_city->projets = NULL; // Pas de projets au moment de la création
    map->Villes[x][y] = new_city; // Place la ville sur la carte
    map->Unites[x][y] = NULL; // Assure qu'il n'y a pas d'unité sur la case de la ville
    return 1; // Succès de la création de la ville
}

Ville* get_city_by_position(Map* map, int x, int y) {
    Ville* city = map->Villes[x][y];
    return city;
}

void destroy_city(Game* game, Ville* city) {
    if (city == NULL) return;
    int voisins[6][2];
    int voisinsbis[6][2];
    GetVoisins(city->x, city->y, voisins); // Récupère les cases entourant la ville
    for (int i = 0; i < 6; i++) {
        int x = voisins[i][0];
        int y = voisins[i][1];
        if (x >= 0 && x < Hauteur && y >= 0 && y < Largeur) {
            city_remove_tile(city, x, y, game->units); // Retire les cases entourant la ville de la ville
            GetVoisins(x, y, voisinsbis); // Récupère les cases entourant les cases entourant la ville
            for (int j = 0; j < 6; j++) {
                int x2 = voisinsbis[j][0];
                int y2 = voisinsbis[j][1];
                if (x2 >= 0 && x2 < Hauteur && y2 >= 0 && y2 < Largeur) {
                    city_remove_tile(city, x2, y2, game->units); // Retire les cases entourant les cases entourant la ville de la ville
                }
            }
        }
    }
    free(city->projets); // Libère la mémoire allouée pour les projets de la ville
    free(city); // Libère la mémoire allouée pour la ville elle-même
    remove_from_list(game->villes, city, sizeof(Ville*)); // Retire la ville de la liste des villes du jeu

}

int number_of_cities(Game* game) {
    return get_list_size(game->villes); // Retourne le nombre de villes en utilisant la fonction get_list_size sur la liste chainée
}

int ville_exists(Map* map, int x, int y) {
    return map->Villes[x][y] != NULL;
}

int is_city_destroyed(Ville* city) {
    return city->hp <= 0 || city->population <= 0;
}

void attack_city(Game* game, Ville* city, int damage) {
    city->hp -= damage;
    if (is_city_destroyed(city)) {
        destroy_city(game, city);
    }
}

void city_add_tile(Ville* city, int x, int y, Map* map) {
    if (map->Villes[x][y] != NULL) return; // Il y a déjà une ville à cette position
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

void city_remove_tile(Ville* city, int x, int y, Map* map) {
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

void update_city_size(Ville* city, Map* map) {
    int size = city->size;
    int pop = city->population;
    if (pop <= 9 && size == 1) return; //cas où la taille ne change pas
    if (pop > 9 && pop <= 25 && size == 2) return;
    if (pop > 25 && size == 3) return;
    if (pop > 9 && pop <= 25 && size == 1){
        int voisins[6][2];
        GetVoisins(city->x, city->y, voisins); //récupère les cases entourant la ville
        for (int i = 0; i < 6; i++) {
            int x = voisins[i][0];
            int y = voisins[i][1];
            if (x >= 0 && x < Hauteur && y >= 0 && y < Largeur) {
                city_add_tile(city, x, y, map); //ajoute les cases entourant la ville à la ville
            }
        }
        city->size = 2;
        return;
    }
    if (pop > 9 && pop <= 25 && size == 1){
        int voisins[6][2];
        GetVoisins(city->x, city->y, voisins); //récupère les cases entourant la ville
        for (int i = 0; i < 6; i++) {
            int x = voisins[i][0];
            int y = voisins[i][1];
            if (x >= 0 && x < Hauteur && y >= 0 && y < Largeur) {
                city_add_tile(city, x, y, map); //ajoute les cases entourant la ville à la ville
            }
        }
        city->size = 2;
        return;
    }
    if (pop < 10 && size == 2){
        int voisins[6][2];
        GetVoisins(city->x, city->y, voisins); //récupère les cases entourant la ville
        for (int i = 0; i < 6; i++) {
            int x = voisins[i][0];
            int y = voisins[i][1];
            if (x >= 0 && x < Hauteur && y >= 0 && y < Largeur) {
                city_remove_tile(city, x, y, map); //retire les cases entourant la ville de la ville
            }
        }
        city->size = 1;
        return;
    }

    if (pop > 25 && size == 2){
        int voisins[6][2];
        int voisinsbis[6][2];
        GetVoisins(city->x, city->y, voisins); //récupère les cases entourant la ville
        for (int i = 0; i < 6; i++) {
            int x = voisins[i][0];
            int y = voisins[i][1];
            if (x >= 0 && x < Hauteur && y >= 0 && y < Largeur) {
                city_add_tile(city, x, y, map); //ajoute les cases entourant la ville à la ville
                GetVoisins(x, y, voisinsbis); //récupère les cases entourant les cases entourant la ville
                for (int j = 0; j < 6; j++) {
                    int x2 = voisinsbis[j][0];
                    int y2 = voisinsbis[j][1];
                    if (x2 >= 0 && x2 < Hauteur && y2 >= 0 && y2 < Largeur) {
                        city_add_tile(city, x2, y2, map); //ajoute les cases entourant les cases entourant la ville à la ville
                    }
                }
            }
            if (x >= 0 && x < Hauteur && y >= 0 && y < Largeur) {
                city_add_tile(city, x, y, map); //ajoute les cases entourant la ville à la ville
            }
        }
        city->size = 3;
        return;
    }
}

void update_all_cities_size(Game* game, Map* map) {
    for(List* l = game->villes; l != NULL; l = l->next){
        Ville* city = (Ville*)l->data;
        update_city_size(city, map);
    }
}

void update_city_population(Game* game,Ville* city) {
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
            city->population = 0;
            destroy_city(game, city); // La ville est détruite si la population tombe à 0
        }
    }
}

void update_all_cities_population(Game* game) {
    for(List* l = game->villes; l != NULL; l = l->next){
        Ville* city = (Ville*)l->data;
        update_city_population(game, city);
    }
}