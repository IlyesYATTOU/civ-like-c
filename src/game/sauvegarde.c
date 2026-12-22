#include "sauvegarde.h"
#include "cities.h"
#include "technologies.h"
#include "unit.h"
#include "barbares.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void clear_loaded_state(Game* game, Map* map) {
    game_clear(game, map);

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
    // Technologies débloquées : écrites avant les villes et les unités, qui en dépendent au chargement
    fprintf(file, "TECH_PROGRESS,%d\n", save_tech_progress());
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
    // Sauvegarder les camps barbares
    for (int i =0; i<map->hauteur; i++) {
        for (int j=0; j<map->largeur; j++) {
            if (map->cases[i][j].camp != NULL) {
                fprintf(file, "CAMP,%d,%d\n", j, i);
            }
        }
    }
    fclose(file);
    return 1; // Succès de la sauvegarde
}

// Lit le champ suivant de la ligne découpée par strtok, ou -1 s'il manque
static int next_int(void) {
    char* token = strtok(NULL, ",");
    return token != NULL ? atoi(token) : -1;
}

int load_game(Game* game, Map* map, const char* filename) {
    if(game == NULL || map == NULL || filename == NULL) {
        return 0; // Échec du chargement en raison de paramètres invalides
    }
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        return 0; // Échec de l'ouverture du fichier
    }

    // Le fichier doit commencer par la ligne GAME : on le vérifie avant d'effacer la partie en cours
    char line[256];
    if (fgets(line, sizeof(line), file) == NULL || strncmp(line, "GAME,", 5) != 0) {
        fclose(file);
        return 0;
    }
    rewind(file);

    clear_loaded_state(game, map);

    while (fgets(line, sizeof(line), file)) {
        char* token = strtok(line, ",");
        if (token == NULL) continue;
        if (strcmp(token, "CITY") == 0) {
            int x = next_int();
            int y = next_int();
            int population = next_int();
            int production = next_int();
            int hp = next_int();
            int id = next_int();
            int food_total = next_int();
            int batiments = next_int();
            int projet = next_int();
            recreate_city(game, map, x, y, population, production, hp, id, food_total, batiments, projet);
        } else if (strcmp(token, "UNIT") == 0) {
            int type = next_int();
            int x = next_int();
            int y = next_int();
            int hp = next_int();
            int attack = next_int();
            int defense = next_int();
            int ally = next_int();
            int pm = next_int();
            int id = next_int();
            recreate_unit(game, map, type, x, y, hp, attack, defense, ally, pm, id);
        } else if (strcmp(token, "TECH_PROGRESS") == 0) {
            int progress = next_int();
            load_tech_progress(game, progress);
        } else if (strcmp(token, "GAME") == 0) {
            int seed = next_int();
            int hauteur = next_int();
            int largeur = next_int();
            init_map_size(map, hauteur, largeur); // Initialiser la taille de la carte avant de charger les villes et unités
            game->tour = next_int();
            game->science_totale = next_int();
            game->or_total = next_int();
            game->nb_ville = next_int();
            game->nb_units = next_int();
            int current_tech_index = next_int();
            if (current_tech_index >= 0 && current_tech_index < NodeCount) {
                game->current_tech = nodes[current_tech_index].tech;
            } else {
                game->current_tech = NULL;
            }
            map->seed = seed;
            generate_map(map, seed); // Générer la carte avec la seed sauvegardée pour recréer la même carte
        } else if (strcmp(token, "CAMP") == 0) {
            int x = next_int();
            int y = next_int();
            create_camp(x, y, map, game); // Recréer les camps barbares à leurs positions sauvegardées
        } 
    }
    fclose(file);
    return 1;
}


int recreate_unit(Game* game, Map* map, int type, int x, int y, int hp, int attack, int defense, int ally, int pm, int id) {
    if(map == NULL || game == NULL || x < 0 || y < 0 || x >= map_effective_width(map) || y >= map_effective_height(map) || map->cases[y][x].unit != NULL || type < 0 || type >= NB_UNIT_TYPES || hp <= 0 || attack < 0 || defense < 0 || ally < 0 || ally > 1 || pm < 0 || id < 0) {
        return 0; // Échec de la recréation de l'unité
    }
    Unit* unit = malloc(sizeof(Unit));
    unit->type = (UnitType)type;
    snprintf(unit->name, sizeof(unit->name), "%s", unit_type_name(unit->type));
    unit->x = x;
    unit->y = y;
    unit->hp = hp;
    unit->attack = attack;
    unit->defense = defense;
    unit->ally = ally;
    unit->pm = pm;
    unit->pm_max = unit_table[type].pm_max + (ally ? is_unlocked(equitation) : 0); // L'équitation ne profite pas aux barbares
    unit->id = id;
    game->units = create_list(game->units, &unit, sizeof(Unit*));
    map->cases[y][x].unit = unit; // Associer l'unité à la case correspondante sur la carte
    return 1; // Succès de la recréation de l'unité
}

int recreate_city(Game* game, Map* map, int x, int y, int population, int production, int hp, int id, int food_total, int batiments, int projet) {
    if(map == NULL || game == NULL || x < 0 || y < 0 || x >= map_effective_width(map) || y >= map_effective_height(map) || map->cases[y][x].ville != NULL || population < 0 || production < 0 || hp <= 0 || id < 0 || food_total < 0) {
        return 0; // Échec de la recréation de la ville
    }
    Ville* city = malloc(sizeof(Ville));
    city->x = x;
    city->y = y;
    city->forest = 0; // Recompté par city_add_tile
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
    city->projet = NULL;
    game->villes = create_list(game->villes, &city, sizeof(Ville*));
    city_add_tile(city, y, x, map, game); // Associe la ville à sa propre case
    int_to_batiment(batiments, game, city); // Convertir l'entier en structure de bâtiments
    if (projet > 0) {
        city_add_project(city, int_to_projet(projet)); // Associer le projet en cours à la ville
    }
    city_update_size(city, map, game); // Mettre à jour la taille de la ville en fonction de sa population
    return 1; // Succès de la recréation de la ville
}
