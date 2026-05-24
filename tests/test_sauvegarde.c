#include "../src/game/cities.h"
#include "../src/game/map.h"
#include "../src/game/game.h"
#include "../src/game/deplacement.h"
#include "../src/game/unit.h"
#include "../src/game/sauvegarde.h"
#include <signal.h>
#include <snow.h>

#include <stdlib.h>
#include <stdio.h>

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
        destroy_map(map);
        destroy_list(game->villes);
        free(game);
    }

    it("saves and loads the game state correctly") {
        // Set up some game state
        unit_create(COLON, 5, 5, map, game);
        city_create(game, map, 5, 5);
        Ville* city = city_get_by_position(map, 5, 5);
        city->population = 20;
        city_update_size(city, map, game);
        unit_create(GUERRIER, 6, 5, map, game);

        // Save the game state
        int save_result = save_game(game, map, "test_save.csv");
        assert(save_result == 1, "Game should be saved successfully");

        // Create new empty game state to load into
        Game loaded_game;
        Map loaded_map;
        memset(&loaded_game, 0, sizeof(Game));
        memset(&loaded_map, 0, sizeof(Map));
        generate_map(&loaded_map, 67); // Generate a new map to load onto

        // Load the game state
        int load_result = load_game(&loaded_game, &loaded_map, "test_save.csv");
        assert(load_result == 1, "Game should be loaded successfully");

        // Verify loaded state matches original state
        Ville* loaded_city = city_get_by_position(&loaded_map, 5, 5);
        assert(loaded_city != NULL, "Loaded city should exist at (5, 5)");
        assert(loaded_city->population == 20, "Loaded city should have correct population");
        assert(loaded_city->size == city->size, "Loaded city should have correct size");
        
        Unit* loaded_unit = loaded_map.cases[5][6].unit;
        assert(loaded_unit != NULL && loaded_unit->type == GUERRIER && loaded_unit->x == 6 && loaded_unit->y == 5, "Loaded unit should match the original unit");
    }
    it("handles city size changes correctly when loading") {
        // Set up some game state with a city that has grown
        unit_create(COLON, 5, 5, map, game);
        city_create(game, map, 5, 5);
        Ville* city = city_get_by_position(map, 5, 5);
        city->population = 20;
        city_update_size(city, map, game);
        unit_create(GUERRIER, 6, 5, map, game);
        unit_create(GUERRIER, 5, 6, map, game);

        // Save the game state
        int save_result = save_game(game, map, "test_save.csv");
        assert(save_result == 1, "Game should be saved successfully");
        // Create new empty game state to load into
        Game loaded_game;
        Map loaded_map;
        memset(&loaded_game, 0, sizeof(Game));
        memset(&loaded_map, 0, sizeof(Map));
        generate_map(&loaded_map, 67); // Generate a new map to load onto
        // Load the game state
        int load_result = load_game(&loaded_game, &loaded_map, "test_save.csv");
        assert(load_result == 1, "Game should be loaded successfully");
        // Verify loaded city has correct size and tiles
        Ville* loaded_city = city_get_by_position(&loaded_map, 5, 5);
        assert(loaded_city != NULL, "Loaded city should exist at (5, 5)");
        assert(loaded_city->population == 20, "Loaded city should have correct population");
        assert(loaded_city->size == city->size, "Loaded city should have correct size");
        // Check that the tiles around the city are correctly assigned to the city
        Ville* city_tile1 = city_get_by_position(&loaded_map, 5, 6);
        Ville* city_tile2 = city_get_by_position(&loaded_map, 6, 5);
        assert(city_tile1 == loaded_city, "Tile at (5, 6) should belong to the loaded city");
        assert(city_tile2 == loaded_city, "Tile at (6, 5) should belong to the loaded city");
    }
}

snow_main();