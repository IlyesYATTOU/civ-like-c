#include "sauvegarde.h"
#include "cities.h"
#include "technologies.h"
#include "unit.h"
#include <string.h>

int save_game(Game* game, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        return 0; // Échec de l'ouverture du fichier
    }

    // Sauvegarder les informations du jeu
    fprintf(file, "%d,%d,%d,%d,%d,%d\n", game->tour, game->science_totale, game->or_total, game->nb_ville, game->nb_units, get_node_index(game->current_tech));
    // Sauvegarder les villes
    for (List* ville = game->villes; ville != NULL; ville = ville->next) {
        Ville* city = *(Ville**)ville->data;
        fprintf(file, "CITY,%d,%d,%d,%d,%d,%d,%d\n", city->x, city->y, city->population, city->production, city->hp, city->id, city->food_total);
    }
    // Sauvegarder les unités
    for (List* unit = game->units; unit != NULL; unit = unit->next) {
        Unit* u = *(Unit**)unit->data;
        fprintf(file, "UNIT,%d,%d,%d,%d,%d,%d,%d,%d,%d\n", type_to_int(u->type), u->x, u->y, u->hp, u->attack, u->defense, u->ally, u->pm, u->id);
    }
    // Sauvegarde des technologies débloquées
    fprintf(file, "TECH_PROGRESS,%d\n", save_tech_progress());

    // TODO: Sauvegarder les autres éléments du jeu (projets en cours, bâtiments, etc.)

    fclose(file);
    return 1; // Succès de la sauvegarde
}

int load_game(Game* game, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        return 0; // Échec de l'ouverture du fichier
    }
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
            Ville* city = malloc(sizeof(Ville));
            city->x = x;
            city->y = y;
            city->population = population;
            city->production = production;
            city->hp = hp;
            city->id = id;
            city->food_total = food_total;
            game->villes = create_list(game->villes, &city, sizeof(Ville*));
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
        } else if (strcmp(token, "TECH_PROGRESS") == 0) {
            int progress = atoi(strtok(NULL, ","));
            load_tech_progress(game, progress);
        } else {
            // Gérer les autres types de lignes si nécessaire
        }
    }
    return 0;

}

int load_tech_progress(Game* game, int progress) {
    for (int i = 0; i < NodeCount; i++) {
        if (progress & (1 << i)) { // Si le i-ème bit de progress est à 1, la technologie est débloquée
            game->science_totale = 200; // Donne suffisamment de science pour débloquer la technologie
            unlock_tech(nodes[i].tech, game);
        }
    }
    return 1; // Succès du chargement de la progression des technologies
}

