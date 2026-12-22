#include "../src/game/cities.h"
#include "../src/game/map.h"
#include "../src/game/game.h"
#include "../src/game/deplacement.h"
#include "../src/game/unit.h"
#include "../src/game/sauvegarde.h"
#include "../src/game/barbares.h"
#include "../src/game/cities.h"
#include <signal.h>
#include "../src/ressources/snow.h"
#include <stdlib.h>
#include <stdio.h>

static void free_loaded_state(Game* game, Map* map) {
    if (game == NULL || map == NULL) return;
    while (game->units != NULL) {
        Unit* u = *(Unit**)game->units->data;
        free_unit(u, map, game);
    }
    int mh = map_effective_height(map);
    int mw = map_effective_width(map);
    for (int y = 0; y < mh; y++) {
        for (int x = 0; x < mw; x++) {
            if (map->cases[y][x].camp != NULL) {
                destroy_camp(x, y, map, game);
            }
        }
    }
    destroy_map(map);
    destroy_list(game->villes);
}

describe(Sauvegarde) {
    Game* game;
    Map* map;

    before_each() {
        game = calloc(1, sizeof(Game));
        map = calloc(1, sizeof(Map));
        game_init(game);
        generate_map(map, 67);
    }

    after_each() {
        while (game->units != NULL) {
            Unit* unit = *(Unit**)game->units->data;
            free_unit(unit, map, game);
        }
        for (int y = 0; y < map_effective_height(map); y++) {
            for (int x = 0; x < map_effective_width(map); x++) {
                if (map->cases[y][x].camp != NULL) {
                    destroy_camp(x, y, map, game);
                }
            }
        }
        destroy_map(map);
        destroy_list(game->villes);
        free(game);
        free(map);
    }

    it("saves and loads the game state correctly") {
        // Création d'une unité et d'une ville pour tester la sauvegarde
        unit_create(COLON, 5, 5, map, game);
        city_create(game, map, 5, 5);
        Ville* city = city_get_by_position(map, 5, 5);
        city->population = 20;
        city_update_size(city, map, game);
        unit_create(GUERRIER, 6, 5, map, game);

        // Sauvegarde du jeu
        int save_result = save_game(game, map, "test_save.csv");
        assert(save_result == 1, "Game should be saved successfully");

        // Création d'un nouvel état de jeu vide pour le chargement
        Game loaded_game;
        Map loaded_map;
        memset(&loaded_game, 0, sizeof(Game));
        memset(&loaded_map, 0, sizeof(Map));
        generate_map(&loaded_map, 67); // Generate a new map to load onto

        // Chargement de la sauvegarde
        int load_result = load_game(&loaded_game, &loaded_map, "test_save.csv");
        assert(load_result == 1, "Game should be loaded successfully");

        // Comparaison de l'état chargé avec l'état original
        assert(loaded_game.tour == game->tour, "Loaded game should have the same turn number");
        assert(loaded_game.nb_ville == game->nb_ville, "Loaded game should have the same number of cities");
        assert(loaded_game.nb_units == game->nb_units, "Loaded game should have the same number of units");
        assert(loaded_game.science_totale == game->science_totale, "Loaded game should have the same total science");
        assert(loaded_game.or_total == game->or_total, "Loaded game should have the same total gold");
        // Vérification de la ville chargée
        Ville* loaded_city = city_get_by_position(&loaded_map, 5, 5);
        assert(loaded_city != NULL, "Loaded city should exist at (5, 5)");
        assert(loaded_city->population == 20, "Loaded city should have correct population");
        assert(loaded_city->size == city->size, "Loaded city should have correct size");
        
        // Vérification de l'unité chargée
        Unit* loaded_unit = loaded_map.cases[5][6].unit;
        assert(loaded_unit != NULL && loaded_unit->type == GUERRIER && loaded_unit->x == 6 && loaded_unit->y == 5, "Loaded unit should match the original unit");
        (void)loaded_unit;
        free_loaded_state(&loaded_game, &loaded_map);
    }
    it("handles city size changes correctly when loading") {
        // Set up some game state with a city that has grown
        unit_create(COLON, 5, 5, map, game);
        city_create(game, map, 5, 5);
        Ville* city = city_get_by_position(map, 5, 5);
        city->population = 20;
        city_update_size(city, map, game);
        // Save the game state
        int save_result = save_game(game, map, "test_save.csv");
        assert(save_result == 1, "Game should be saved successfully");
        // Create new empty game state to load into
        Game* loaded_game = calloc(1, sizeof(Game));
        Map* loaded_map = calloc(1, sizeof(Map));

        generate_map(loaded_map, 67); // Generate a new map to load onto
        // Load the game state
        int load_result = load_game(loaded_game, loaded_map, "test_save.csv");
        assert(load_result == 1, "Game should be loaded successfully");
        // Verify loaded city has correct size and tiles
        Ville* loaded_city = city_get_by_position(loaded_map, 5, 5);
        assert(loaded_city != NULL, "Loaded city should exist at (5, 5)");
        assert(loaded_city->population == 20, "Loaded city should have correct population");
        assert(loaded_city->size == city->size, "Loaded city should have correct size");
        // Check that the tiles around the city are correctly assigned to the city
        Ville* city_tile1 = city_get_by_position(  loaded_map, 5, 6);
        Ville* city_tile2 = city_get_by_position(loaded_map, 6, 5);
        assert(city_tile1 == loaded_city, "Tile at (5, 6) should belong to the loaded city");
        assert(city_tile2 == loaded_city, "Tile at (6, 5) should belong to the loaded city");
        free_loaded_state(loaded_game, loaded_map);
        free(loaded_game);
        free(loaded_map);
    }
    it("restores barbarian camps correctly when loading") {
        // Create some barbarian camps on the map
        create_camp(3, 4, map, game);
        create_camp(6, 7, map, game);
        assert(map->cases[4][3].camp != NULL, "Barbarian camp should be created at (3, 4)");
        assert(map->cases[7][6].camp != NULL, "Barbarian camp should be created at (6, 7)");
        // Save the game state
        int save_result = save_game(game, map, "test_save.csv");
        assert(save_result == 1, "Game should be saved successfully");
        // Create new empty game state to load into
        Game* loaded_game = calloc(1, sizeof(Game));
        Map* loaded_map = calloc(1, sizeof(Map));
        generate_map(loaded_map, 67); // Generate a new map to load onto
        // Load the game state
        int load_result = load_game(loaded_game, loaded_map, "test_save.csv");
        assert(load_result == 1, "Game should be loaded successfully");
        // Verify that the barbarian camps are restored at the correct locations
        assert(loaded_map->cases[4][3].camp != NULL, "Barbarian camp should be restored at (3, 4)");
        assert(loaded_map->cases[7][6].camp != NULL, "Barbarian camp should be restored at (6, 7)");
        free_loaded_state(loaded_game, loaded_map);
        free(loaded_game);
        free(loaded_map);
    }
    it("recreates city buildings successfully when loading") {
        // Create a city and add some buildings to it
        unit_create(COLON, 5, 5, map, game);
        city_create(game, map, 5, 5);
        Ville* city = city_get_by_position(map, 5, 5);
        city->population = 20;
        city_update_size(city, map, game);
        force_build(city, Projet_Caserne, game);
        force_build(city, Projet_Grenier, game);
        force_build(city, Projet_Atelier, game);
        force_build(city, Projet_Biblioteque, game);
        force_build(city, Projet_Marche, game);
        force_build(city, Projet_Muraille, game);
        assert(city->batiments->atelier == true, "City should have an atelier before saving");
        assert(batiment_to_int(city->batiments) == 63, "City should have all buildings (bitmask 63) before saving");
        // Save the game state
        int save_result = save_game(game, map, "test_save.csv");
        assert(save_result == 1, "Game should be saved successfully");
        // Create new empty game state to load into
        Game* loaded_game = calloc(1, sizeof(Game));
        Map* loaded_map = calloc(1, sizeof(Map));
        generate_map(loaded_map, 67); // Generate a new map to load onto
        // Load the game state
        int load_result = load_game(loaded_game, loaded_map, "test_save.csv");
        assert(load_result == 1, "Game should be loaded successfully");
        // Verify that the city's buildings are restored correctly
        Ville* loaded_city = city_get_by_position(loaded_map, 5, 5);
        assert(loaded_city != NULL, "Loaded city should exist at (5, 5)");
        assert(loaded_city->batiments->atelier == true, "Loaded city should have an atelier");
        assert(batiment_to_int(loaded_city->batiments) == 63, "Loaded city should have all buildings (bitmask 63)");
        assert(entretien_cities(loaded_game) == 8, "Loaded city should have the same total maintenance cost as the original city");
        free_loaded_state(loaded_game, loaded_map);
        free(loaded_game);
        free(loaded_map);
    }
    it("recreates city projects successfully when loading") {
        // Create a city and start a project
        unit_create(COLON, 5, 5, map, game);
        city_create(game, map, 5, 5);
        Ville* city = city_get_by_position(map, 5, 5);
        city->population = 20;
        city_update_size(city, map, game);
        city_add_project(city, Projet_Caserne);
        assert(city->projet != NULL && city->projet->type == Projet_Caserne, "City should have an active Caserne project before saving");
        // Save the game state
        int save_result = save_game(game, map, "test_save.csv");
        assert(save_result == 1, "Game should be saved successfully");
        // Create new empty game state to load into
        Game* loaded_game = calloc(1, sizeof(Game));
        Map* loaded_map = calloc(1, sizeof(Map));
        generate_map(loaded_map, 67); // Generate a new map to load onto
        // Load the game state
        int load_result = load_game(loaded_game, loaded_map, "test_save.csv");
        assert(load_result == 1, "Game should be loaded successfully");
        // Verify that the city's project is restored correctly
        Ville* loaded_city = city_get_by_position(loaded_map, 5, 5);
        assert(loaded_city != NULL, "Loaded city should exist at (5, 5)");
        assert(loaded_city->projet != NULL && loaded_city->projet->type == Projet_Caserne, "Loaded city should have an active Caserne project");
        free_loaded_state(loaded_game, loaded_map);
        free(loaded_game);
        free(loaded_map);
    }
    it("restores science, current research and technology-dependent projects") {
        NodeCount = 0;
        to_unlock = 0;
        Tech* root = init_tech_tree();
        game->science_totale = 1000;
        unlock_tech(artisanat, game);
        game->science_totale = 1000;
        unlock_tech(equitation, game);
        game->science_totale = 42;
        game->current_tech = ecriture;

        unit_create(COLON, 5, 5, map, game);
        city_create(game, map, 5, 5);
        Ville* city = city_get_by_position(map, 5, 5);
        force_build(city, Projet_Caserne, game);
        city_add_project(city, Projet_Guerrier);
        assert(city->projet != NULL, "City should have an active Guerrier project before saving");
        unit_create(GUERRIER, 6, 5, map, game);
        asserteq_int(save_game(game, map, "test_save.csv"), 1);

        // On repart d'un arbre de technologies neuf, comme au lancement du jeu
        free_from_root(root);
        NodeCount = 0;
        to_unlock = 0;
        root = init_tech_tree();
        asserteq_int(load_game(game, map, "test_save.csv"), 1);

        asserteq_int(game->science_totale, 42);
        asserteq_ptr(game->current_tech, ecriture);
        asserteq_int(is_unlocked(artisanat), 1);
        city = city_get_by_position(map, 5, 5);
        assert(city->projet != NULL && city->projet->type == Projet_Guerrier, "Guerrier project should be restored");
        Unit* unit = map->cases[5][6].unit;
        asserteq_int(unit->pm_max, 4);
        asserteq_str(unit->name, "Guerrier");

        free_from_root(root);
        NodeCount = 0;
        to_unlock = 0;
        artisanat = equitation = ecriture = commerce = maconnerie = NULL;
        agriculture = irrigation = chasse = NULL;
    }
    it("refuses a file that is not a save and survives truncated lines") {
        FILE* file = fopen("test_save.csv", "w");
        fputs("\nn'importe quoi\n", file);
        fclose(file);
        int hauteur = map->hauteur;
        asserteq_int(load_game(game, map, "test_save.csv"), 0);
        asserteq_int(map->hauteur, hauteur, "The current game should be left untouched");

        file = fopen("test_save.csv", "w");
        fputs("GAME,67,30,40,3,0,10,0,0,-1\nCITY,5\nUNIT\n\nCAMP,2\n", file);
        fclose(file);
        asserteq_int(load_game(game, map, "test_save.csv"), 1);
        asserteq_int(map->hauteur, 30);
        asserteq_int(map->largeur, 40);
        asserteq_ptr(game->villes, NULL);
        asserteq_ptr(game->units, NULL);
    }
}

snow_main();
