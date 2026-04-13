#include "../src/game/cities.h"
#include "../src/game/map.h"
#include "../src/game/game.h"
#include "../src/game/deplacement.h"
#include <signal.h>
#include "../snow/snow.h"

#include <stdlib.h>
#include <stdio.h>

describe(City){
    Game* game;
    Map* map;

    before_each() {
        game = calloc(1, sizeof(Game));
        map = calloc(1, sizeof(Map));
        game_init(game);
        generate_map(map);
    }

    after_each() {
        destroy_map(map);
        destroy_list(game->villes);
        free(game);
    }

    it("creates a city at the specified location") {
        // Place a colon at (5, 5)
        Unit colon = { .type = Colon, .x = 5, .y = 5, .ally = 1 };
        map->Unites[5][5] = &colon;

        int result = city_create(game, map, 5, 5);
        assert(result == 1, "City should be created successfully");
        Ville* city = city_get_by_position(map, 5, 5);
        assert(city != NULL, "City should be retrievable by position");
        assert(city->x == 5 && city->y == 5, "City should be at the correct position");
    }

    it("does not create a city if there is no colon") {
        int result = city_create(game, map, 5, 5);
        assert(result == 0, "City should not be created without a  colon unit");
        Ville* city = city_get_by_position(map, 5, 5);
        assert(city == NULL, "No city should be retrievable at this position");
        Unit* unit = malloc(sizeof(Unit));
        unit->type = Guerrier;
        unit->x = 5;
        unit->y = 5;
        map->Unites[5][5] = unit;
        result = city_create(game, map, 5, 5);
        assert(result == 0, "City should not be created with a non-colon unit");
        city = city_get_by_position(map, 5, 5);
        assert(city == NULL, "No city should be retrievable at this position");
        assert(map->Unites[5][5] == unit, "Unit should still be present at this position");   
    }

    it("destroys a city if its population drops to 0") {
        // Place a colon at (5, 5) and create a city
        Unit colon = { .type = Colon, .x = 5, .y = 5, .ally = 1 };
        map->Unites[5][5] = &colon;
        int result = city_create(game, map, 5, 5);
        assert(result == 1, "City should be created successfully");
        Ville* city = city_get_by_position(map, 5, 5);
        assert(city != NULL, "City should be retrievable by position");
        city->population = 0; // Set population to 0
        city->food_total = 0; // Set food to 0 to trigger destruction
        city->food_tour = 0;
        city_update_population(game, map, city); // Update population which should trigger destruction
        asserteq_ptr(city_get_by_position(map, 5, 5), NULL, "City should no longer be retrievable at this position");
    }
    it("updates city size based on population") {
        // Place a colon at (5, 5) and create a city
        Unit colon = { .type = Colon, .x = 5, .y = 5, .ally = 1 };
        map->Unites[5][5] = &colon;
        int result = city_create(game, map, 5, 5);
        assert(result == 1, "City should be created successfully");
        Ville* city = city_get_by_position(map, 5, 5);
        assert(city != NULL, "City should be retrievable by position");
        city->population = 15; // Set population to 15
        city_update_size(city, map, game); // Update size which should set size to 2
        assert(city->size == 2, "City size should be updated to 2 for population of 15");
        city->population = 30; // Set population to 30
        city_update_size(city, map, game); // Update size which should set size to 3
        assert(city->size == 3, "City size should be updated to 3 for population of 30");
    }
    it("does not update city size if population is unchanged") {
        // Place a colon at (5, 5) and create a city
        Unit colon = { .type = Colon, .x = 5, .y = 5, .ally = 1 };
        map->Unites[5][5] = &colon;
        int result = city_create(game, map, 5, 5);
        assert(result == 1, "City should be created successfully");
        Ville* city = city_get_by_position(map, 5, 5);
        assert(city != NULL, "City should be retrievable by position");
        city->population = 15; // Set population to 15
        city_update_size(city, map, game); // Update size which should set size to 2
        assert(city->size == 2, "City size should be updated to 2 for population of 15");
        city_update_size(city, map, game); // Update size again without changing population
        assert(city->size == 2, "City size should remain at 2 if population is unchanged");
    }
    it("city_is_older getter works as intended") {
        // Place two colons at (5, 5) and (7, 7) and create two cities
        Unit colon1 = { .type = Colon, .x = 5, .y = 5, .ally = 1 };
        Unit colon2 = { .type = Colon, .x = 7, .y = 7, .ally = 1 };
        map->Unites[5][5] = &colon1;
        map->Unites[7][7] = &colon2;
        int result1 = city_create(game, map, 5, 5);
        int result2 = city_create(game, map, 7, 7);
        assert(result1 == 1 && result2 == 1, "Both cities should be created successfully");
        Ville* city1 = city_get_by_position(map, 5, 5);
        Ville* city2 = city_get_by_position(map, 7, 7);
        assert(city1 != NULL && city2 != NULL, "Both cities should be retrievable by position");
        assert(city_is_older(city1, city2, game) == 1, "City at (5, 5) should be older than city at (7, 7)");
        assert(city_is_older(city2, city1, game) == 0, "City at (7, 7) should not be older than city at (5, 5)");
    }
    it("city_is_older returns 0 if either city is NULL") {
        Ville* city1 = NULL;
        Ville* city2 = malloc(sizeof(Ville));
        city2->id = 1; // Set id to ensure it's not considered older
        assert(city_is_older(city1, city2, game) == 0, "city_is_older should return 0 if the first city is NULL");
        assert(city_is_older(city2, city1, game) == 0, "city_is_older should return 0 if the second city is NULL");
        free(city2);
    }
    it("expands and contracts city size correctly") {
        // Place a colon at (5, 5) and create a city
        Unit colon = { .type = Colon, .x = 5, .y = 5, .ally = 1 };
        map->Unites[5][5] = &colon;
        int result = city_create(game, map, 5, 5);
        assert(result == 1, "City should be created successfully");
        Ville* city = city_get_by_position(map, 5, 5);
        assert(city != NULL, "City should be retrievable by position");
        city->population = 15; // Set population to 15
        city_update_size(city, map, game); // Update size which should set size to 2
        assert(city->size == 2, "City size should be updated to 2 for population of 15");
        city->population = 30; // Set population to 30
        city_update_size(city, map, game); // Update size which should set size to 3
        assert(city->size == 3, "City size should be updated to 3 for population of 30");
        city->population = 5; // Set population back down to 5
        city_update_size(city, map, game); // Update size which should set size back to 1
        assert(city->size == 1, "City size should contract back to 1 for population of 5");
    }
    it("does not create a city if there is already a city at the location") {
        // Place a colon at (5, 5) and create a city
        Unit colon = { .type = Colon, .x = 5, .y = 5, .ally = 1 };
        map->Unites[5][5] = &colon;
        int result1 = city_create(game, map, 5, 5);
        assert(result1 == 1, "City should be created successfully");
        int result2 = city_create(game, map, 5, 5);
        assert(result2 == 0, "City should not be created if there is already a city at the location");
    }
    it("adds tyles to a city correctly when it grows") {
        // Place a colon at (5, 5) and create a city
        Unit colon = { .type = Colon, .x = 5, .y = 5, .ally = 1 };
        map->Unites[5][5] = &colon;
        int result = city_create(game, map, 5, 5);
        assert(result == 1, "City should be created successfully");
        Ville* city = city_get_by_position(map, 5, 5);
        assert(city != NULL, "City should be retrievable by position");
        city->population = 15; // Set population to 15
        city_update_size(city, map, game); // Update size which should set size to 2
        colon = (Unit){ .type = Colon, .x = 5, .y = 5, .ally = 1 };
        map->Unites[5][7] = &colon; // Place a colon on one of the new tiles
        result = city_create(game, map, 5, 7);
        assert(result == 1, "City should be created successfully");
        Ville* city2 = city_get_by_position(map, 5, 7);
        city2->population = 15; // Set population to 15
        city_update_size(city2, map, game); // Update size which should set size to 2
        assert(city2->size == 2, "City should have expanded");
        Ville* city3 = city_get_by_position(map, 5, 6);
        asserteq_ptr(city3, city, "The tile at (5, 6) should now belong to the city at (5, 5), as it is older than the city at (5, 7)");
    }
}

snow_main();
