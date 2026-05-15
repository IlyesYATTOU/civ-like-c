#include "../src/game/cities.h"
#include "../src/game/map.h"
#include "../src/game/game.h"
#include "../src/game/deplacement.h"
#include <signal.h>
#include <snow.h>

#include <stdlib.h>
#include <stdio.h>

describe(Ville){
    Game* game;
    Map* map;

    before_each() {
        game = calloc(1, sizeof(Game));
        map = calloc(1, sizeof(Map));
        game_init(game);
        generate_map(map, 42);
    }

    after_each() {
        destroy_map(map);
        destroy_list(game->villes);
        free(game);
    }

    it("creates a city at the specified location") {
        Unit colon = { .type = Colon, .x = 5, .y = 5, .ally = 1 };
        map->cases[5][5].unit = &colon;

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
        map->cases[5][5].unit = unit;
        result = city_create(game, map, 5, 5);
        assert(result == 0, "City should not be created with a non-colon unit");
        city = city_get_by_position(map, 5, 5);
        assert(city == NULL, "No city should be retrievable at this position");
        assert(map->cases[5][5].unit == unit, "Unit should still be present at this position");   
    }

    it("destroys a city if its population drops to 0") {
        // Place a colon at (5, 5) and create a city
        Unit colon = { .type = Colon, .x = 5, .y = 5, .ally = 1 };
        map->cases[5][5].unit = &colon;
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
        map->cases[5][5].unit = &colon;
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
        map->cases[5][5].unit = &colon;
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
        Unit colon1 = { .type = Colon, .x = 1, .y = 1, .ally = 1 };
        Unit colon2 = { .type = Colon, .x = 7, .y = 7, .ally = 1 };
        map->cases[1][1].unit = &colon1;
        map->cases[7][7].unit = &colon2;
        int result1 = city_create(game, map, 1, 1);
        int result2 = city_create(game, map, 7, 7);
        assert(result1 == 1 && result2 == 1, "Both cities should be created successfully");
        Ville* city1 = city_get_by_position(map, 1, 1);
        Ville* city2 = city_get_by_position(map, 7, 7);
        assert(city1 != NULL && city2 != NULL, "Both cities should be retrievable by position");
        assert(city_is_older(city1, city2, game) == 1, "City at (1, 1) should be older than city at (7, 7)");
        assert(city_is_older(city2, city1, game) == 0, "City at (7, 7) should not be older than city at (1, 1)");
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
        Unit colon = { .type = Colon, .x = 5, .y = 5, .ally = 1 };
        map->cases[5][5].unit = &colon;
        city_create(game, map, 5, 5);
        Ville* city = city_get_by_position(map, 5, 5);
        city->population = 15;
        city_update_size(city, map, game);
        asserteq_int(city->size, 2, "City size should be updated to 2 for population of 15");
        city->population = 30;
        city_update_size(city, map, game);
        asserteq_int(city->size, 3, "City size should be updated to 3 for population of 30");
        city->population = 5;
        city_update_size(city, map, game);
        asserteq_int(city->size, 1, "City size should contract back to 1 for population of 5");
    }
    it("does not create a city if there is already a city at the location") {
        // Place a colon at (5, 5) and create a city
        Unit colon = { .type = Colon, .x = 5, .y = 5, .ally = 1 };
        map->cases[5][5].unit = &colon;
        int result1 = city_create(game, map, 5, 5);
        assert(result1 == 1, "City should be created successfully");
        int result2 = city_create(game, map, 5, 5);
        assert(result2 == 0, "City should not be created if there is already a city at the location");
    }
    it("handles out of bounds correctly when updating city size") {
        // Place a colon at (0, 0) and create a city
        Unit colon = { .type = Colon, .x = 0, .y = 0, .ally = 1 };
        map->cases[0][0].unit = &colon;
        int result = city_create(game, map, 0, 0);
        assert(result == 1, "City should be created successfully");
        Ville* city = city_get_by_position(map, 0, 0);
        assert(city != NULL, "City should be retrievable by position");
        city->population = 15; // Set population to 15
        city_update_size(city, map, game); // Update size which should set size to 2 without crashing
        assert(city->size == 2, "City size should be updated to 2 for population of 15 even at the edge of the map");
    }
    it("does not create a city within 4 tiles of another city") {
        // Place a colon at (5, 5) and create a city
        Unit colon = { .type = Colon, .x = 5, .y = 5, .ally = 1 };
        map->cases[5][5].unit = &colon;
        int result = city_create(game, map, 5, 5);
        assert(result == 1, "City should be created successfully");
        Ville* city = city_get_by_position(map, 5, 5);
        assert(city != NULL, "City should be retrievable by position");
        Unit* colon2 = malloc(sizeof(Unit));
        colon2->type = Colon;
        colon2->x = 5;
        colon2->y = 7;
        colon2->ally = 1;
        map->cases[5][7].unit = colon2; // Too close to the city at (5, 5)
        result = city_create(game, map, 5, 7);
        assert(result == 0, "City should not be created if another city is within 4 tiles");
        asserteq_ptr(city_get_by_position(map, 5, 7), NULL, "No city should be created at (5, 7)");
        Ville* city3 = city_get_by_position(map, 5, 6);
        asserteq_ptr(city3, city, "The tile at (5, 6) should belong to the existing city at (5, 5)");
    }
    it("handles adding removing tiles from a city correctly when it grows andshrinks") {
        // Place a colon at (5, 5) and create a city
        Unit colon = { .type = Colon, .x = 5, .y = 5, .ally = 1 };
        map->cases[5][5].unit = &colon;
        int result = city_create(game, map, 5, 5);
        assert(result == 1, "City should be created successfully");
        Ville* city = city_get_by_position(map, 5, 5);
        assert(city != NULL, "City should be retrievable by position");
        city->population = 30; // Set population to 30
        city_update_size(city, map, game); // Update size which should set size to 3
        assert(city->size == 3, "City size should be updated to 3 for population of 30");
        city->population = 5; // Set population back down to 5
        city_update_size(city, map, game); // Update size which should set size back to 1
        assert(city->size == 1, "City size should contract back to 1 for population of 5");
        Ville* city2 = city_get_by_position(map, 5, 7);
        asserteq_ptr(city2, NULL, "The tile at (5, 7) should no longer belong to the city at (5, 5)");
    }
    it("handles city ressources correctly when it grows and shrinks") {
        Unit colon = { .type = Colon, .x = 5, .y = 5, .ally = 1 };
        map->cases[5][5].TypeDeTerrain = Plaine;
        map->cases[5][4].TypeDeTerrain = Montagne;
        map->cases[5][6].TypeDeTerrain = Eau;
        map->cases[4][5].TypeDeTerrain = Foret;
        map->cases[4][6].TypeDeTerrain = Plaine;
        map->cases[6][6].TypeDeTerrain = Desert;
        map->cases[6][5].TypeDeTerrain = Toundra;
        map->cases[5][5].unit = &colon;
        city_create(game, map, 5, 5);
        Ville* city = city_get_by_position(map, 5, 5);
        city->population = 15;
        city_update_size(city, map, game);
        asserteq_int(city->food_tour, 16, "City should gain food from the new tiles when it grows to size 2");
        asserteq_int(city->production_tour, 15, "City should gain production from the Montagne tile");
        asserteq_int(city->science_tour, 1, "City should gain 1 science from the Montagne tile");
        asserteq_int(city->or_tour, 3, "City should gain 2 or from the Desert tile and 1 or from the Eau tile");
        city->population = 15;
        city_update_size(city, map, game);
        city->population = 5;
        city_update_size(city, map, game);
        asserteq_int(city->food_tour, 4, "City should lose resources from the removed tiles when it shrinks");
    }
    it("does not crash when updating size of a city with out of bounds tiles") {
        Unit colon = { .type = Colon, .x = 0, .y = 0, .ally = 1 };
        map->cases[0][0].unit = &colon;
        city_create(game, map, 0, 0);
        Ville* city = city_get_by_position(map, 0, 0);
        city->population = 15;
        city_update_size(city, map, game); // Should not crash even though some neighboring tiles are out of bounds
        assert(city->size == 2, "City size should be updated to 2 for population of 15 even with out of bounds tiles");
    }
    it("updates city health correctly when attacked") {
        Unit colon = { .type = Colon, .x = 5, .y = 5, .ally = 1 };
        map->cases[5][5].unit = &colon;
        city_create(game, map, 5, 5);
        Ville* city = city_get_by_position(map, 5, 5);
        city->defense = 10;
        city->hp = 10; // Set initial health
        city_attack(game, map, city, 5); // Attack the city with 5 damage
        assert(city->hp == 5, "City health should be reduced by the enemy's attack value");
        city_update_health(city); // Update health which should check for attack status
        assert(city->hp == 5, "City should not have regenerated health yet since it was attacked this turn");
        city_update_health(city); // Update health which should check for attack status
        assert(city->hp == 10, "City should have regenerated health since it wasn't attacked this turn");
    }
    it("handles projects and buildings correctly") {
        Unit colon = { .type = Colon, .x = 5, .y = 5, .ally = 1 };
        map->cases[5][5].unit   = &colon;
        city_create(game, map, 5, 5);
        Ville* city = city_get_by_position(map, 5, 5);
        city_add_project(city, Projet_Biblioteque); 
        city->production = 100;
        city_complete_project(game, map, city);
        assert(city->batiments->biblioteque == true, "Biblioteque building should be completed after project is finished");
        asserteq_int(city->science_tour, 4, "City should gain 4 science from the Biblioteque project");
        asserteq_int(city->production, 50, "City production should be reduced by the project cost after completion");
        city_add_project(city, Projet_Biblioteque); // Try to start the same project again
        city->production = 100;
        asserteq_ptr(city->projet, NULL, "City should not be able to start a project that is already completed");
        city_complete_project(game, map, city);
        assert(city->batiments->biblioteque == true, "Biblioteque building should still be completed");
        asserteq_int(city->production, 100, "City production should not be reduced since the project was not started again");
        asserteq_int(city->science_tour, 4, "City science should not increase since the project was not completed again");
        asserteq_int(entretien_cities(game), 1, "City entretien should be 2 from the completed Biblioteque project");
    }
    it("handles project completion with insufficient production") {
        Unit colon = { .type = Colon, .x = 5, .y = 5, .ally = 1 };
        map->cases[5][5].unit   = &colon;
        city_create(game, map, 5, 5);
        Ville* city = city_get_by_position(map, 5, 5);
        city_add_project(city, Projet_Caserne); 
        city->production = 50; // Not enough to complete the project
        city_complete_project(game, map, city);
        assert(city->batiments->caserne == false, "Caserne building should not be completed if production is insufficient");
        asserteq_int(city->production, 50, "City production should not be reduced if the project is not completed");
        asserteq_int(entretien_cities(game), 0, "City entretien should be 0 if no projects are completed");
    }
}

snow_main();
