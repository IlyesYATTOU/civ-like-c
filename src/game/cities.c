#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#include "../ressources/list.h"
#include "cities.h"
#include "map.h"
#include "game.h"
#include "deplacement.h"
#include "unit.h"
#include "technologies.h"

bool strike = false;
bool sacrificed = false;

static void free_voisins_array(int** array, int nb) {
    if (array == NULL) return;
    for (int i = 0; i < nb; i++) free(array[i]);
    free(array);
}

int** create_voisins_array(int y, int x) {
    int** array = malloc(6 * sizeof(int*));
    for (int i = 0; i < 6; i++) {
        array[i] = malloc(2 * sizeof(int));
    }
    int VoisinPaire[6][2] = {
    {-1, 0},  // haut
    {-1, -1}, // haut-gauche
    {0, -1},  // gauche
    {1, 0},   // bas
    {0, 1},   // droite
    {-1, 1}   // haut-droite
};
    int VoisinImpaire[6][2] = {
    {-1, 0},  // haut
    {0, -1},  // gauche
    {1, -1},  // bas-gauche
    {1, 0},   // bas
    {1, 1},   // bas-droite
    {0, 1}    // droite
};
    for (int i = 0; i < 6; i++) {
        if (x % 2 == 0) {
            array[i][0] = y + VoisinPaire[i][0];
            array[i][1] = x + VoisinPaire[i][1];
        } else {
            array[i][0] = y + VoisinImpaire[i][0];
            array[i][1] = x + VoisinImpaire[i][1];
        }
    }
    return array;
}
/*
int** create_voisins_array2(int y, int x) {
    int** array = malloc(12 * sizeof(int*));
    for (int i = 0; i < 12; i++) array[i] = malloc(2 * sizeof(int));
    int VoisinPaire2[12][2] = {{0,-2},{1,-2},{2,-1},{2,0},{2,1},{1,2},{0,2},{-1,2},{-2,1},{-2,0},{-2,-1},{-1,-2}};
    int VoisinImpaire2[12][2] = {{0,-2},{1,-1},{2,0},{1,1},{0,2},{-1,1},{-2,0},{-1,-1},{0,-2},{1,-2},{2,-1},{1,0}};
    for (int i = 0; i < 12; i++) {
        if (x % 2 == 0) {
            array[i][0] = y + VoisinPaire2[i][0];
            array[i][1] = x + VoisinPaire2[i][1];
        } else {
            array[i][0] = y + VoisinImpaire2[i][0];
            array[i][1] = x + VoisinImpaire2[i][1];
        }
    }
    return array;
}

int** create_voisins_array3(int y, int x) {
    int** array = malloc(18 * sizeof(int*));
    for (int i = 0; i < 18; i++) array[i] = malloc(2 * sizeof(int));
    int VoisinPaire3[18][2] = {{0,-3},{1,-3},{2,-2},{3,-1},{3,0},{3,1},{2,2},{1,2},{0,3},{-1,2},{-2,2},{-3,1},{-3,0},{-3,-1},{-2,-2},{-1,-3},{3,-2},{-3,-2}};
    int VoisinImpaire3[18][2] = {{0,-3},{1,-2},{2,-2},{3,-1},{3,0},{3,1},{3,2},{2,2},{1,3},{0,3},{-1,3},{-2,2},{-3,2},{-3,1},{-3,0},{3,-1},{-2,-2},{-1,-2}};
    for (int i = 0; i < 18; i++) {
        if (x % 2 == 0) {
            array[i][0] = y + VoisinPaire3[i][0];
            array[i][1] = x + VoisinPaire3[i][1];
        } else {
            array[i][0] = y + VoisinImpaire3[i][0];
            array[i][1] = x + VoisinImpaire3[i][1];
        }
    }
    return array;
}
*/

int city_create(Game* game, Map* map, int y, int x) {
    int map_height = map_effective_height(map);
    int map_width = map_effective_width(map);
    if (y < 0 || y >= map_height || x < 0 || x >= map_width) {
        return 0; // La position est hors de la carte
    }
    if (map->cases[y][x].ville != NULL || map->cases[y][x].TypeDeTerrain == Eau) {
        return 0; // Il y a déjà une ville à cette position
    }
    Unit* unit = map->cases[y][x].unit;
    if (unit == NULL || unit->ally == 0 || unit->type != COLON) {
        return 0; // Il n'y a pas de colon alliée à cette position
    }
    for(List* l = game->villes; l != NULL; l = l->next) {
        Ville* city = *(Ville**)l->data;
        if (distanceHexa(city->x, city->y, x, y) < 4) {
            return 0; // Il y a déjà une ville trop proche
        }
    }

    Ville* new_city = malloc(sizeof(Ville));
    new_city->y = y;
    new_city->x = x;
    new_city->forest = 0; // Initialement, la ville n'a pas de cases forestières
    new_city->food_tour = 0;
    new_city->food_total = 0;
    new_city->population = 1;
    new_city->production_tour = 0;
    new_city->production = 0;
    new_city->science_tour = 0;
    new_city->or_tour = 0;
    new_city->id = game->nb_ville; // L'id de la ville est basé sur le nombre de villes existantes
    new_city->hp = 100; // Valeur d'HP initiale pour une ville
    new_city->defense = 10; // Valeur de défense initiale pour une ville
    new_city->size = 1; // Taille initiale d'une ville
    new_city->entretien = 0; // Pas d'entretien au moment de la création
    new_city->projet = NULL; // Pas de projets au moment de la création
    Batiments* batiments = malloc(sizeof(Batiments));
    batiments->caserne = false;
    batiments->grenier = false;
    batiments->atelier = false;
    batiments->biblioteque = false;
    batiments->marche = false;
    batiments->muraille = false;
    new_city->batiments = batiments;
    game->villes = create_list(game->villes, &new_city, sizeof(Ville*));
    game->nb_ville++;
    city_add_tile(new_city, y, x, map, game); // Associe la ville à sa propre case
    int** voisins = create_voisins_array(y, x);
    city_add_multiple_tiles(new_city, map, 6, voisins, game); // Associe la ville aux cases entourant la ville
    map->cases[y][x].unit = NULL; // Assure qu'il n'y a pas d'unité sur la case de la ville
    free_unit(unit,map, game); // Détruit le colon qui a servi à créer la ville
    free_voisins_array(voisins, 6); // Libère la mémoire allouée pour les voisins
    return 1; // Succès de la création de la ville
}

int city_is_older(Ville* city1, Ville* city2, Game* game) {
    (void)game;
    if (city1 == NULL || city2 == NULL) {
        return 0; // Si l'une des villes est nulle, on ne peut pas les comparer
    }
    return city1->id < city2->id; // Une ville est plus ancienne si son id de création est plus petit
}

Ville* city_get_by_position(Map* map, int y, int x) {
    Ville* city = map->cases[y][x].ville;
    return city;
}

void city_destroy(Game* game, Map* map, Ville* city) {
    if (city == NULL) return;
    int y_min = city->y - 3;
    int y_max = city->y + 3;
    int x_min = city->x - 3;
    int x_max = city->x + 3;

    if (y_min < 0) y_min = 0;
    int map_height = map_effective_height(map);
    int map_width = map_effective_width(map);
    if (y_max >= map_height) y_max = map_height - 1;
    if (x_min < 0) x_min = 0;
    if (x_max >= map_width) x_max = map_width - 1;

    for (int y = y_min; y <= y_max; y++) {
        for (int x = x_min; x <= x_max; x++) {
            if (distanceHexa(city->x, city->y, x, y) <= 3) {
                city_remove_tile(city, y, x, map);
            }
        }
    }
    free(city->projet); // Libère la mémoire allouée pour les projets de la ville
    free(city->batiments); // Libère la mémoire allouée pour les bâtiments de la ville
    game->villes = remove_from_list(game->villes, &city, sizeof(Ville*)); // Retire la ville de la liste des villes du jeu
    free(city); // Libère la mémoire allouée pour la ville elle-même
}

int number_of_cities(Game* game) {
    return get_list_size(game->villes); // Retourne le nombre de villes en utilisant la fonction get_list_size sur la liste chainée
}

int city_exists(Map* map, int y, int x) {
    return map->cases[y][x].ville != NULL;
}

int city_is_destroyed(Ville* city) {
    return city == NULL || city->hp <= 0 || city->population <= 0;
}

void city_attack(Game* game, Map* map, Ville* city, int damage) {
    if (city == NULL) return;
    city->hp -= damage;
    if (city->hp < 0) city->hp = 0; // Prevent negative HP values
    city->is_attacked = true; // Marque la ville comme ayant été attaquée ce tour-ci
    if (city_is_destroyed(city)) {
        city_destroy(game, map, city);
    }
}

void city_add_tile(Ville* city, int y, int x, Map* map, Game* game) {
    if(city == NULL) return; // La ville n'existe pas
    int map_height = map_effective_height(map);
    int map_width = map_effective_width(map);
    if(y < 0 || y >= map_height || x < 0 || x >= map_width) return; // La position est hors de la carte
    Ville* current_city = map->cases[y][x].ville;
    if (current_city == city) return; // La case appartient déjà à cette ville
    if (current_city != NULL) {
        if (distanceHexa(city->x, city->y, x, y) < distanceHexa(current_city->x, current_city->y, x, y) || city_is_older(city, current_city, game)) {
            city_remove_tile(current_city, y, x, map); // Retire la ville actuelle de la case
        }
        else {
            return; // La ville actuelle est plus proche de cette case que la ville que nous essayons d'ajouter
        }
    }
    map->cases[y][x].ville = city; // Associe la ville à la nouvelle case
    switch (map->cases[y][x].TypeDeTerrain) {
    case Plaine:
        city->production_tour += 1;
        city->food_tour += 2;
        break;
    case Foret:
        city->production_tour += 2;
        city->food_tour += 1;
        city->forest++; // Compte le nombre de cases forestières dans la ville pour calculer la production de nourriture si la chasse est débloquée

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
        int y = voisins[i][0];
        int x = voisins[i][1];
        city_add_tile(city, y, x, map, game); // Ajoute les cases entourant la ville à la ville
    }
}

void city_remove_tile(Ville* city, int y, int x, Map* map) {
    if (city == NULL) return; // La ville n'existe pas
    int map_height = map_effective_height(map);
    int map_width = map_effective_width(map);
    if (y < 0 || y >= map_height || x < 0 || x >= map_width) return; // La position est hors de la carte
    if (map->cases[y][x].ville == NULL) return; // Il n'y a pas de ville à cette position
    map->cases[y][x].ville = NULL; // Désassocie la ville et la case
    switch (map->cases[y][x].TypeDeTerrain) {
    case Plaine:
        city->production_tour -= 1;
        city->food_tour -= 2;
        break;
    case Foret:
        city->production_tour -= 2;
        city->food_tour -= 1;
            if (city->forest > 0) city->forest--;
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
        int y = voisins[i][0];
        int x = voisins[i][1];
        city_remove_tile(city, y, x, map); // Retire les cases entourant la ville de la ville
    }
}

/* void city_update_size(Ville* city, Map* map, Game* game) {
    int size = city->size;
    int pop = city->population;
    int** voisins3 = create_voisins_array3(city->y, city->x); //récupère les cases entourant la ville
    int** voisins2 = create_voisins_array2(city->y, city->x); //récupère les cases entourant les cases entourant la ville
    if(pop < 10){
        if(size == 2){
            city_remove_multiple_tiles(city, map, 12, voisins2); // Retire les cases entourant la ville de la ville       
        }
        else if (size == 3){
            city_remove_multiple_tiles(city, map, 18, voisins3); // Retire les cases entourant la ville de la ville
            city_remove_multiple_tiles(city, map, 12, voisins2); // Retire les cases entourant les cases entourant la ville de la ville
        }
        city->size = 1;
    }
    else if (pop >= 10 && pop <= 25){
        if (size == 1) {
            city_add_multiple_tiles(city, map, 12, voisins2, game); // Ajoute les cases entourant la ville à la ville
        }
        else if(size == 3){
            city_remove_multiple_tiles(city, map, 18, voisins3); // Retire les cases entourant les cases entourant la ville de la ville
        }
        city->size = 2;
    }
    else if (pop > 25){
        if(size == 1){
            city_add_multiple_tiles(city, map, 18, voisins3, game); // Ajoute les cases entourant la ville à la ville
            city_add_multiple_tiles(city, map, 12, voisins2, game); // Ajoute les cases entourant les cases entourant la ville à la ville
        }
        else if(size == 2){
            city_add_multiple_tiles(city, map, 18, voisins3, game); // Ajoute les cases entourant les cases entourant la ville à la ville
        }
        city->size = 3;
    }
    free_voisins_array(voisins3, 18); // Libère la mémoire allouée pour les voisins
    free_voisins_array(voisins2, 12);
}
 */
void city_update_all_sizes(Game* game, Map* map) {
    for(List* l = game->villes; l != NULL; l = l->next){
        Ville* city = *(Ville**)l->data;
        city_update_size(city, map, game);
    }
}

void city_update_population(Game* game, Map* map, Ville* city) {
    city->food_total += city->food_tour*(1+0.1*is_unlocked(agriculture)+0.2*is_unlocked(irrigation)) - 2*city->population + city->forest*is_unlocked(chasse); //la nourriture nécessaire pour nourrir la population est de 2 par habitant
    int croissance = 20 + 10*city->population;
    if(city->batiments->grenier) croissance /= 1.5; // Un grenier augmente la croissance de la ville
    if(city->food_total >= croissance) {
        city->population++;
        city->food_total = 0;
    }
    else if (city->food_total < 0) {
        if (city->population > 1){
            city->population--;
            city->food_total = 0;
        }
        else city_destroy(game, map, city); // La ville est détruite si la population tombe à 0
    }
}

void city_update_all_populations(Game* game, Map* map) {
    for(List* l = game->villes; l != NULL; ){
        List* next = l->next;
        Ville* city = *(Ville**)l->data;
        city_update_population(game, map, city);
        l = next;
    }
}

void city_add_project(Ville* city, Projet_type type) {
    if (city == NULL || city->projet != NULL) return; // La ville n'existe pas ou a déjà un projet en cours
    if (type < 0) return; // Invalid project type, don't allocate
    int cout;
    int entretien;
    switch (type) {
    case Projet_Colon:
        cout = 50;
        entretien = 0;
        break;
    case Projet_Guerrier:
        if(!city->batiments->caserne || !is_unlocked(artisanat)) return; // La ville n'a pas de caserne ou la technologie nécessaire n'est pas encore débloquée
        cout = 70;
        entretien = 1;
        break;
    case Projet_Grenier:
        if (city->batiments->grenier) return; // La ville a déjà un grenier
        cout = 30;
        entretien = 1;
        break;
    case Projet_Atelier:
        if (city->batiments->atelier) return; // La ville a déjà un atelier
        cout = 40;
        entretien = 1;
        break;
    case Projet_Biblioteque:
        if (city->batiments->biblioteque || (ecriture != NULL && !is_unlocked(ecriture))) return; // La ville a déjà une bibliothèque
        cout = 50;
        entretien = 1;
        break;
    case Projet_Marche:
        if (city->batiments->marche || (commerce != NULL && !is_unlocked(commerce))) return; // La ville a déjà un marché
        cout = 40;
        entretien = 1;
        break;
    case Projet_Caserne:
        if (city->batiments->caserne) return; // La ville a déjà une caserne
        cout = 60;
        entretien = 2;
        break;
    case Projet_Muraille:
        if (city->batiments->muraille || (maconnerie != NULL && !is_unlocked(maconnerie))) return; // La ville a déjà une muraille ou la technologie nécessaire n'est pas encore débloquée
        cout = 80;
        entretien = 2;
        break;
    default:
        break;
    }
    city->projet = malloc(sizeof(Projet)); // Alloue de la mémoire pour le nouveau projet
    city->projet->type = type;
    city->projet->cout = cout;
    city->projet->entretien = entretien;
}

void city_complete_project(Game* game, Map* map, Ville* city) {
    if (city == NULL || city->projet == NULL) return; // La ville ou le projet n'existe pas
    if (city->production < city->projet->cout) return; // La ville n'a pas encore produit assez pour compléter le projet
    city->production -= city->projet->cout; // Déduit le coût du projet de la production de la ville
    switch (city->projet->type) {
    case Projet_Colon: {
        int result_c = unit_create(COLON, city->x, city->y, map, game);
        if (!result_c) return; // La création de l'unité a échoué
        break;
    }
    case Projet_Guerrier: {
        if (!city->batiments->caserne) return; // La ville n'a pas de caserne
        int result_g = unit_create(GUERRIER, city->x, city->y, map, game);
        if (!result_g) return; // La création de l'unité a échoué
        break;
    }
    case Projet_Grenier:
        city->batiments->grenier = true;
        city->food_tour += 3;
        break;
    case Projet_Atelier:
        city->batiments->atelier = true;
        city->production_tour += 3;
        break;
    case Projet_Biblioteque:
        city->batiments->biblioteque = true;
        city->science_tour += 4;
        break;
    case Projet_Marche:
        city->batiments->marche = true;
        city->or_tour +=3;
        break;
    case Projet_Caserne:
        city->batiments->caserne = true;
        // Permet de créer des unités militaires dans la ville
        break;
    case Projet_Muraille:
        city->batiments->muraille = true;
        city->defense *= 2;
        // Augmente les points de défense de la ville
        break;
    default:
        break;
    }
    city->entretien += city->projet->entretien; // Ajoute l'entretien du projet à l'entretien total de la ville
    free(city->projet); // Libère la mémoire allouée pour le projet une fois qu'il est complété
    city->projet = NULL; // Réinitialise le projet de la ville
}


void city_update_defense(Ville* city) {
    if (city == NULL) return; // La ville n'existe pas
    city->defense = 10*city->population;
    if (city->batiments->muraille) city->defense *= 2;
    if (city->hp > city->defense) city->hp = city->defense;
}

void city_update_all_defenses(Game* game) {
    for(List* l = game->villes; l != NULL; l = l->next){
        Ville* city = *(Ville**)l->data;
        city_update_defense(city);
    }
}

void city_update_health(Ville* city) {
    if (city == NULL) return; // La ville n'existe pas
    if (!city->is_attacked) city->hp += city->defense / 2;
    if (city->hp > city->defense) city->hp = city->defense;
    else city->is_attacked = false;
}

void city_update_all_healths(Game* game) {
    for(List* l = game->villes; l != NULL; l = l->next){
        Ville* city = *(Ville**)l->data;
        city_update_health(city);
    }
}

int entretien_cities(Game* game) {
    int total_entretien = 0;
    for (List* l = game->villes; l != NULL; l = l->next) {
        Ville* city = *(Ville**)l->data;
        total_entretien += city->entretien;
    }
    return total_entretien;
}

int tour_sans_prod = 0;

void update_gold(Game* game, Map* map) {
    sacrificed = false;
    strike = false;
    int total_or = 0;
    for (List* l = game->villes; l != NULL; l = l->next) {
        Ville* city = *(Ville**)l->data;
        total_or += city->or_tour;     
    }
    game->or_total += total_or*(1+0.1*is_unlocked(commerce)) - entretien_cities(game) - entretient_units(game);// Le marché augmente la production d'or de la ville
    if (game->or_total < 0) {
        game->or_total = 0;
        List* allies = unit_ally_list(game);
        int unit_count = get_list_size(allies);
            if (unit_count > 0) {
                int idx = rand() % unit_count;
                void* pdata = get_from_list(allies, idx);
                Unit* sacrifice = NULL;
                if (pdata != NULL){
                    sacrifice = *(Unit**)pdata;
                    sacrificed = true;
                }
                free_unit(sacrifice, map, game); // Sacrifie une unité aléatoire pour compenser le manque d'or
        } else {
            strike = true;
            half_production(game);
            cities_no_production(game);
        }
        destroy_list(allies);
    } else {
        tour_sans_prod = 0; // Réinitialise le compteur de tours sans production si le joueur a de l'or
    }
    if (tour_sans_prod >= 5) {
        game->status = 2; // Défaite si le joueur n'a plus de production pendant 5 tours consécutifs
    }
}

void half_production(Game* game) {
    for (List* l = game->villes; l != NULL; l = l->next) {
        Ville* city = *(Ville**)l->data;
        city->production /= 2; // Réduit de moitié la production de chaque ville
    }
}

int cities_no_production(Game* game) {
    for (List* l = game->villes; l != NULL; l = l->next) {
        Ville* city = *(Ville**)l->data;
        if (city->production > 0) {
            tour_sans_prod = 0;
            return 0; // Il y a au moins une ville avec de la production
        }
    }
    tour_sans_prod++;
    if (tour_sans_prod >= 5) {
        game->status = 2; // Défaite si le joueur n'a plus de production pendant 5 tours consécutifs
    }
    return 1; // Aucune ville n'a de production
}

void city_update_production(Game* game, Map* map, Ville* city) {
    if (city == NULL || game == NULL || map == NULL || city->projet == NULL) return; // Les paramètres sont invalides ou la ville n'a pas de projet en cours
    city->production += city->production_tour*(1+0.1*is_unlocked(artisanat)); // La production est augmentée par les technologies de métallurgie et de machines
    city_complete_project(game, map, city);
}

void city_update_all_productions(Game* game, Map* map) {
    if(game == NULL) return;
    for(List* l = game->villes; l != NULL; l = l->next){
        Ville* city = *(Ville**)l->data;
        city_update_production(game, map, city);
    }
}

void city_expand_recursive(Ville* city, Map* map, Game* game, int y, int x, int distance) {
    if (distance <= 0) return;

    int** voisins = create_voisins_array(y, x);
    for (int i = 0; i < 6; i++) {
        int ny = voisins[i][0];
        int nx = voisins[i][1];

        // On ajoute la case
        city_add_tile(city, ny, nx, map, game);
        
        // On continue l'expansion vers les voisins de cette case
        city_expand_recursive(city, map, game, ny, nx, distance - 1);
    }
    free_voisins_array(voisins, 6);
}


void city_update_size(Ville* city, Map* map, Game* game) {
    int ancienne_taille = city->size;
    
    // Déterminer la nouvelle taille théorique
    if (city->population < 7) city->size = 1;
    else if (city->population <= 19) city->size = 2;
    else city->size = 3;

    // Si la ville a rétréci (ex: perte de population suite à une famine)
    if (city->size < ancienne_taille) {
        city_shrink_to_size(city, map, city->size);
    } 
    // Si la ville a grandi
    else if (city->size > ancienne_taille) {
        city_expand_recursive(city, map, game, city->y, city->x, city->size);
    }
}

void city_shrink_to_size(Ville* city, Map* map, int nouvelle_taille) {
    if (city == NULL) return;
    for (int dy = -3; dy <= 3; dy++) {
        for (int dx = -3; dx <= 3; dx++) {
            int ny = city->y + dy;
            int nx = city->x + dx;
            int map_height = map_effective_height(map);
            int map_width = map_effective_width(map);
            if (ny >= 0 && ny < map_height && nx >= 0 && nx < map_width) {
                if (map->cases[ny][nx].ville == city) {
                    if (distanceHexa(city->x, city->y, nx, ny) > nouvelle_taille) {
                        city_remove_tile(city, ny, nx, map);
                    }
                }
            }
        }
    }
}

int batiment_to_int(Batiments* batiments) {
    int result = 0;
    if (batiments->caserne) result += 1;
    if (batiments->grenier) result += 2;
    if (batiments->atelier) result += 4;
    if (batiments->biblioteque) result += 8;
    if (batiments->marche) result += 16;
    if (batiments->muraille) result += 32;
    return result;
}

int force_build(Ville* city, Projet_type type, Game* game) {
    if(city == NULL || game == NULL) return 0;
    int prod = city->production;
    city_add_project(city, type);
    city->production = 500; // Force la production de la ville pour compléter le projet au prochain tour
    city_complete_project(game, NULL, city); 
    city->production = prod; 
    return 1; 
}

int int_to_batiment(int value, Game* game, Ville* city) {
    if(city == NULL || game == NULL) return 0;
    int ecriture_status = -1;
    int commerce_status = -1;
    int maconnerie_status = -1;
    if (ecriture) { ecriture_status = ecriture->status; ecriture->status = 0; }
    if (commerce) { commerce_status = commerce->status; commerce->status = 0; }
    if (maconnerie) { maconnerie_status = maconnerie->status; maconnerie->status = 0; }
    if (value & 1) force_build(city, Projet_Caserne, game);
    if (value & 2) force_build(city, Projet_Grenier, game);
    if (value & 4) force_build(city, Projet_Atelier, game);
    if (value & 8) force_build(city, Projet_Biblioteque, game);
    if (value & 16) force_build(city, Projet_Marche, game);
    if (value & 32) force_build(city, Projet_Muraille, game);
    if (ecriture && ecriture_status != -1) ecriture->status = ecriture_status;
    if (commerce && commerce_status != -1) commerce->status = commerce_status;
    if (maconnerie && maconnerie_status != -1) maconnerie->status = maconnerie_status;
    return 1;
}

int turn_with_ten_cities = 0;

int city_victory(Game* game){
    if (number_of_cities(game) >= 10) {
        turn_with_ten_cities++;
        if (turn_with_ten_cities >= 5) {
            return 1; // Victoire si le joueur a au moins 10 villes pendant 5 tours consécutifs
        }
    } else {
        turn_with_ten_cities = 0; // Réinitialise le compteur si le joueur redescend en dessous de 10 villes
    }
    return 0; // Pas encore de victoire
}

int city_total_population(Game* game) {
    int total_population = 0;
    for (List* l = game->villes; l != NULL; l = l->next) {
        Ville* city = *(Ville**)l->data;
        total_population += city->population;
    }
    return total_population;
}

int city_projet_to_int(Projet* projet) {
    if (projet == NULL) return 0;
    switch (projet->type) {
        case Projet_Colon: return 1;
        case Projet_Guerrier: return 2;
        case Projet_Grenier: return 3;
        case Projet_Atelier: return 4;
        case Projet_Biblioteque: return 5;
        case Projet_Marche: return 6;
        case Projet_Caserne: return 7;
        case Projet_Muraille: return 8;
        default: return 0;
    }
}

Projet_type int_to_projet(int value) {
    switch (value) {
        case 1: return Projet_Colon;
        case 2: return Projet_Guerrier;
        case 3: return Projet_Grenier;
        case 4: return Projet_Atelier;
        case 5: return Projet_Biblioteque;
        case 6: return Projet_Marche;
        case 7: return Projet_Caserne;
        case 8: return Projet_Muraille;
        default: return -1; // Valeur invalide
    }
}

void free_all_cities(Game* game, Map* map) {
    for (List* l = game->villes; l != NULL; l = l->next) {
        Ville* city = *(Ville**)l->data;
        city_destroy(game, map, city);
    }
    destroy_list(game->villes);
    game->villes = NULL;
}
