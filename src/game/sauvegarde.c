#include "sauvegarde.h"
#include "cities.h"
#include "technologies.h"
#include "unit.h"
#include "barbares.h"
#include <string.h>

static void clear_map_camps(Map* map) {
    if (map == NULL) {
        return;
    }

    int map_height = map_effective_height(map);
    int map_width = map_effective_width(map);

    for (int y = 0; y < map_height; y++) {
        for (int x = 0; x < map_width; x++) {
            if (map->cases[y][x].camp != NULL) {
                free(map->cases[y][x].camp);
                map->cases[y][x].camp = NULL;
            }
        }
    }
}

static void clear_loaded_state(Game* game, Map* map) {
    if (game == NULL || map == NULL) {
        return;
    }

    for (List* l = game->units; l != NULL; ) {
        List* next = l->next;
        Unit* unit = *(Unit**)l->data;
        free_unit(unit, map, game);
        l = next;
    }

    for (List* l = game->villes; l != NULL; ) {
        List* next = l->next;
        Ville* city = *(Ville**)l->data;
        city_destroy(game, map, city);
        l = next;
    }

    clear_map_camps(map);
    free_map_contents(map);

    game->tour = 1;
    game->status = 0;
    game->nb_ville = 0;
    game->nb_units = 0;
    game->science_totale = 0;
    game->or_total = 0;
    game->nb_camp_en_vie = 0;
    game->nb_camp_rase = 0;
    game->nb_barbares_en_vie = 0;
    game->current_tech = NULL;
}

int save_game(Game* game, Map* map, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        return 0; // Échec de l'ouverture du fichier
    }

    // Sauvegarder les informations du jeu
    fprintf(file, "GAME,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",map->seed,map->hauteur,map->largeur, game->tour, game->science_totale, game->or_total, game->nb_ville, game->nb_units, get_node_index(game->current_tech));
    // Sauvegarder les villes
    for (List* ville = game->villes; ville != NULL; ville = ville->next) {
        Ville* city = *(Ville**)ville->data;
        fprintf(file, "CITY,%d,%d,%d,%d,%d,%d,%d,%d,%d\n", city->x, city->y, city->population, city->production, city->hp, city->id, city->food_total, batiment_to_int(city->batiments), city_projet_to_int(city->projet)); // Sauvegarder les villes avec leurs coordonnées, population, production, hp, id, nourriture totale, bâtiments et projet en cours
    }
    // Sauvegarder les unités
    for (List* unit = game->units; unit != NULL; unit = unit->next) {
        Unit* u = *(Unit**)unit->data;
        fprintf(file, "UNIT,%d,%d,%d,%d,%d,%d,%d,%d,%d\n", type_to_int(u->type), u->x, u->y, u->hp, u->attack, u->defense, u->ally, u->pm, u->id);
    }
    // Sauvegarde des technologies débloquées
    fprintf(file, "TECH_PROGRESS,%d\n", save_tech_progress());

    // TODO: Sauvegarder les autres éléments du jeu (projets en cours, bâtiments, etc.)
    for (int i =0; i<map->hauteur; i++) {
        for (int j=0; j<map->largeur; j++) {
            if (map->cases[i][j].camp != NULL) {
                fprintf(file, "CAMP,%d,%d\n", j, i); // Sauvegarder les camps barbares avec leurs coordonnées
            }
        }
    }
    fclose(file);
    return 1; // Succès de la sauvegarde
}

int load_game(Game* game, Map* map, const char* filename) {
    if(game == NULL || map == NULL || filename == NULL) {
        return 0; // Échec du chargement en raison de paramètres invalides
    }
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        return 0; // Échec de l'ouverture du fichier
    }

    clear_loaded_state(game, map);

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        char* token = strtok(line, ",");
        if (strcmp(token, "CITY") == 0) {
            int x = atoi(strtok(NULL, ","));
            int y = atoi(strtok(NULL, ","));
            int population = atoi(strtok(NULL, ","));
            int production = atoi(strtok(NULL, ","));
            int hp = atoi(strtok(NULL, ","));
            int id = atoi(strtok(NULL, ","));
            int food_total = atoi(strtok(NULL, ","));
            int batiments = atoi(strtok(NULL, ","));
            int projet = atoi(strtok(NULL, ","));
            recreate_city(game, map, x, y, population, production, hp, id, food_total, batiments, projet);
        } else if (strcmp(token, "UNIT") == 0) {
            int type = atoi(strtok(NULL, ","));
            int x = atoi(strtok(NULL, ","));
            int y = atoi(strtok(NULL, ","));
            int hp = atoi(strtok(NULL, ","));
            int attack = atoi(strtok(NULL, ","));
            int defense = atoi(strtok(NULL, ","));
            int ally = atoi(strtok(NULL, ","));
            int pm = atoi(strtok(NULL, ","));
            int id = atoi(strtok(NULL, ","));
            recreate_unit(game, map, type, x, y, hp, attack, defense, ally, pm, id);
        } else if (strcmp(token, "TECH_PROGRESS") == 0) {
            int progress = atoi(strtok(NULL, ","));
            load_tech_progress(game, progress);
        } else if (strcmp(token, "GAME") == 0) {
            int seed = atoi(strtok(NULL, ","));
            int hauteur = atoi(strtok(NULL, ","));
            int largeur = atoi(strtok(NULL, ","));
            init_map_size(map, hauteur, largeur); // Initialiser la taille de la carte avant de charger les villes et unités
            game->tour = atoi(strtok(NULL, ","));
            game->science_totale = atoi(strtok(NULL, ","));
            game->or_total = atoi(strtok(NULL, ","));
            game->nb_ville = atoi(strtok(NULL, ","));
            game->nb_units = atoi(strtok(NULL, ","));
            int current_tech_index = atoi(strtok(NULL, ","));
            if (current_tech_index >= 0 && current_tech_index < NodeCount) {
                game->current_tech = nodes[current_tech_index].tech;
            } else {
                game->current_tech = NULL;
            }
            map->seed = seed;
            generate_map(map, seed); // Générer la carte avec la seed sauvegardée pour recréer la même carte
        } else if (strcmp(token, "CAMP") == 0) {
            int x = atoi(strtok(NULL, ","));
            int y = atoi(strtok(NULL, ","));
            create_camp(x, y, map, game); // Recréer les camps barbares à leurs positions sauvegardées
        } 
    }
    fclose(file);
    return 1;
}


int recreate_unit(Game* game, Map* map, int type, int x, int y, int hp, int attack, int defense, int ally, int pm, int id) {
    if(map == NULL || game == NULL || x < 0 || y < 0 || x >= Largeur || y >= Hauteur || map->cases[y][x].unit != NULL || type < 0 || type >= NB_UNIT_TYPES || hp <= 0 || attack < 0 || defense < 0 || ally < 0 || ally > 1 || pm < 0 || id < 0) {
        return 0; // Échec de la recréation de l'unité
    }
    Unit* unit = malloc(sizeof(Unit));
    unit->type = (UnitType)type;
    unit->x = x;
    unit->y = y;
    unit->hp = hp;
    unit->attack = attack;
    unit->defense = defense;
    unit->ally = ally;
    unit->pm = pm;
    unit->id = id;
    game->units = create_list(game->units, &unit, sizeof(Unit*));
    map->cases[y][x].unit = unit; // Associer l'unité à la case correspondante sur la carte
    return 1; // Succès de la recréation de l'unité
}

int recreate_city(Game* game, Map* map, int x, int y, int population, int production, int hp, int id, int food_total, int batiments, int projet) {
    if(map == NULL || game == NULL || x < 0 || y < 0 || x >= Largeur || y >= Hauteur || map->cases[y][x].ville != NULL || population < 0 || production < 0 || hp <= 0 || id < 0 || food_total < 0) {
        return 0; // Échec de la recréation de la ville
    }
    Ville* city = malloc(sizeof(Ville));
    city->x = x;
    city->y = y;
    city->food_tour = 0;
    city->population = population;
    city->production_tour = 0;
    city->production = production;
    city->science_tour = 0;
    city->or_tour = 0;
    city->entretien = 0;
    city->hp = hp;
    city->defense = 10;
    city->id = id;
    city->food_total = food_total;
    city->size = 0; // La taille de la ville sera mise à jour en fonction de sa population
    city->is_attacked = false;
    city->batiments = malloc(sizeof(Batiments));
    city->batiments->caserne = false;
    city->batiments->grenier = false;
    city->batiments->atelier = false;
    city->batiments->biblioteque = false;
    city->batiments->marche = false;
    city->batiments->muraille = false;
    city->projet = NULL; // Initialize projet to avoid freeing garbage in city_add_project
    game->villes = create_list(game->villes, &city, sizeof(Ville*));
    city_add_tile(city, y, x, map, game); // Associe la ville à sa propre case
    int_to_batiment(batiments, game, city); // Convertir l'entier en structure de bâtiments
    if (projet > 0) {
        city_add_project(city, int_to_projet(projet)); // Associer le projet en cours à la ville
    }
    city_update_size(city, map, game); // Mettre à jour la taille de la ville en fonction de sa population
    return 1; // Succès de la recréation de la ville
}