#include "sauvegarde.h"
#include "cities.h"
#include "technologies.h"

int save_game(Game* game, Map* map, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        return 0; // Échec de l'ouverture du fichier
    }

    // Sauvegarder les informations du jeu
    fprintf(file, "%d,%d,%d,%d,%d\n", game->tour, game->science_totale, game->or_total, game->nb_ville, game->nb_units, get_node_index(game->current_tech));
    // Sauvegarder les villes
    for (List* ville = game->villes; ville != NULL; ville = ville->next) {
        Ville* city = *(Ville**)ville->data;
        fprintf(file, "CITY,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n", city->x, city->y, city->population, city->production, city->hp, city->id, city->food_total);
    }
    // Sauvegarder les unités
    for (List* unit = game->units; unit != NULL; unit = unit->next) {
        Unit* u = *(Unit**)unit->data;
        fprintf(file, "UNIT,%d,%d,%d,%d,%d,%d,%d,%d,%d\n", u->type, u->x, u->y, u->hp, u->attack, u->defense, u->ally, u->pm, u->id);
    }
    // Sauvegarde des technologies débloquées
    fprintf(file, "TECH_PROGRESS,%d\n", save_tech_progress(game));

    // TODO: Sauvegarder les autres éléments du jeu (projets en cours, bâtiments, etc.)

    fclose(file);
    return 1; // Succès de la sauvegarde
}

int load_game(Game* game, Map* map, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        return 0; // Échec de l'ouverture du fichier
    }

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

