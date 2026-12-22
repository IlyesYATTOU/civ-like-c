#include "../src/game/cities.h"
#include "../src/game/map.h"
#include "../src/game/game.h"
#include "../src/game/deplacement.h"
#include "../src/game/unit.h"
#include "../src/game/sauvegarde.h"
#include "../src/game/technologies.h"
#include <signal.h>
#include "../src/ressources/snow.h"

#include <stdlib.h>
#include <stdio.h>

describe(Ville){
    Game* game;
    Map* map;

    before_each() {
        game = calloc(1, sizeof(Game));
        map = calloc(1, sizeof(Map));
        game_init(game);
        init_map_size(map, 60, 60);
        generate_map(map, 67); // La seed 67 a été choisi pour l'ensemble des tests car on sait qu'elle n'a pas de case d'eau en (5,5), ce qui bloquerai la création de ville
        init_tech_tree();
    }

    after_each() {
        /* Free units tracked by the game */
        while (game->units != NULL) {
            Unit* unit = *(Unit**)game->units->data;
            free_unit(unit, map, game);
        }
        /* Free any unit pointers directly attached to map cases (not tracked in game->units) */
        for (int y = 0; y < map->hauteur; y++) {
            for (int x = 0; x < map->largeur; x++) {
                if (map->cases[y][x].unit != NULL) {
                    free_unit(map->cases[y][x].unit, map, game);
                }
            }
        }
        /* (No-op) */
        /* Destroy all cities via the official API to ensure projects and buildings
         * are properly freed and the city is removed from the game's list. */
        while (game->villes != NULL) {
            Ville* city = *(Ville**)game->villes->data;
            city_destroy(game, map, city);
        }
        destroy_map(map);
        destroy_list(game->villes);
        free(game);
        free(map);
    }

    it("creates a city at the specified location") {
        assert(game->units == NULL, "Game should have no units at the start of the test");
        unit_create(COLON, 5, 5, map, game);
        assert(map->cases[5][5].unit != NULL, "There should be a unit at (5, 5)");
        int result = city_create(game, map, 5, 5);
        assert(result == 1, "City should be created successfully");
        Ville* city = city_get_by_position(map, 5, 5);
        assert(city != NULL, "City should be retrievable by position");
        assert(city->x == 5 && city->y == 5, "City should be at the correct position");
        assert(map->cases[5][5].ville == city, "Map case should reference the created city");
        assert(map->cases[5][5].unit == NULL, "Unit should be removed from the map case after city creation");
        assert(game->villes != NULL, "Game should reference the created city in its list of cities");
        assert(game->units == NULL, "Game should have no units after city creation");
    }

    it("does not create a city if there is no colon") {
        int result = city_create(game, map, 5, 5);
        assert(result == 0, "City should not be created without a  colon unit");
        Ville* city = city_get_by_position(map, 5, 5);
        assert(city == NULL, "No city should be retrievable at this position");
        unit_create(GUERRIER, 5, 5, map, game);
        Unit* unit = map->cases[5][5].unit;
        result = city_create(game, map, 5, 5);
        assert(result == 0, "City should not be created with a non-colon unit");
        city = city_get_by_position(map, 5, 5);
        assert(city == NULL, "No city should be retrievable at this position");
        assert(map->cases[5][5].unit == unit, "Unit should still be present at this position");   
    }

    it("destroys a city if its population drops to 0") {
        unit_create(COLON, 5, 5, map, game);
        int result = city_create(game, map, 5, 5);
        assert(result == 1, "City should be created successfully");
        Ville* city = city_get_by_position(map, 5, 5);
        assert(city != NULL, "City should be retrievable by position");
        city->population = 1;
        city->food_total = 0;
        city->food_tour = 0;
        city_update_population(game, map, city); // Met à jour la population, ce qui devrait la faire tomber à 0 et détruire la ville
        asserteq_ptr(city_get_by_position(map, 5, 5), NULL, "City should no longer be retrievable at this position");
    }
    it("updates city size based on population") {
        // Place a colon at (5, 5) and create a city
        unit_create(COLON, 5, 5, map, game);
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
        unit_create(COLON, 5, 5, map, game);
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
        unit_create(COLON, 1, 1, map, game);
        unit_create(COLON, 7, 7, map, game);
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
        Ville city2 = {0};
        city2.id = 1; // Set id to ensure it's not considered older
        assert(city_is_older(city1, &city2, game) == 0, "city_is_older should return 0 if the first city is NULL");
        assert(city_is_older(&city2, city1, game) == 0, "city_is_older should return 0 if the second city is NULL");
    }
    it("expands and contracts city size correctly") {
        unit_create(COLON, 5, 5, map, game);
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
        unit_create(COLON, 5, 5, map, game);
        int result1 = city_create(game, map, 5, 5);
        assert(result1 == 1, "City should be created successfully");
        int result2 = city_create(game, map, 5, 5);
        assert(result2 == 0, "City should not be created if there is already a city at the location");
    }
    it("handles out of bounds correctly when updating city size") {
        unit_create(COLON, 0, 0, map, game);
        int result = city_create(game, map, 0, 0);
        assert(result == 1, "City should be created successfully");
        Ville* city = city_get_by_position(map, 0, 0);
        assert(city != NULL, "City should be retrievable by position");
        city->population = 15;
        city_update_size(city, map, game);
        assert(city->size == 2, "City size should be updated to 2 for population of 15 even at the edge of the map");
    }
    it("does not create a city within 4 tiles of another city") {
        unit_create(COLON, 5, 5, map, game);
        int result = city_create(game, map, 5, 5);
        assert(result == 1, "City should be created successfully");
        Ville* city = city_get_by_position(map, 5, 5);
        assert(city != NULL, "City should be retrievable by position");
        Unit* colon2 = malloc(sizeof(Unit));
        colon2->type = COLON;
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
        unit_create(COLON, 5, 5, map,  game);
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
/*     it("handles city ressources correctly when it grows and shrinks") {
        unit_create(COLON, 5, 5, map, game);
        map->cases[5][5].TypeDeTerrain = Plaine;
        map->cases[5][4].TypeDeTerrain = Montagne;
        map->cases[5][6].TypeDeTerrain = Eau;
        map->cases[4][5].TypeDeTerrain = Foret;
        map->cases[4][6].TypeDeTerrain = Plaine;
        map->cases[6][6].TypeDeTerrain = Desert;
        map->cases[6][5].TypeDeTerrain = Toundra;
        unit_create(COLON, 5, 5, map, game);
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
    } */
    it("does not crash when updating size of a city with out of bounds tiles") {
        unit_create(COLON, 0, 0, map, game);
        city_create(game, map, 0, 0);
        Ville* city = city_get_by_position(map, 0, 0);
        city->population = 15;
        city_update_size(city, map, game); // Should not crash even though some neighboring tiles are out of bounds
        assert(city->size == 2, "City size should be updated to 2 for population of 15 even with out of bounds tiles");
    }
    it("updates city health correctly when attacked") {
        unit_create(COLON, 5, 5, map, game);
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
        unit_create(COLON, 5, 5, map, game);
        city_create(game, map, 5, 5);
        init_tech_tree();
        ecriture->status = 0;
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
        asserteq_int(entretien_cities(game), 1, "City entretien should be 1 from the completed Biblioteque project");
    }
    it("handles project completion with insufficient production") {
        unit_create(COLON, 5, 5, map, game);
        city_create(game, map, 5, 5);
        Ville* city = city_get_by_position(map, 5, 5);
        city_add_project(city, Projet_Caserne); 
        city->production = 50; // Not enough to complete the project
        city_complete_project(game, map, city);
        assert(city->batiments->caserne == false, "Caserne building should not be completed if production is insufficient");
        asserteq_int(city->production, 50, "City production should not be reduced if the project is not completed");
        asserteq_int(entretien_cities(game), 0, "City entretien should be 0 if no projects are completed");
    }
    it("Grants victory after enough cities have been protected for 5 turns"){
        int n;
        for(int i = 0; i < 10; i++){
            n = recreate_city(game, map, 5 + 5*i, 5, 15, 100, 10, i, 100, 0, 0);
            assert(n == 1, "City should be created successfully");
        }
        asserteq_int(number_of_cities(game), 10, "There should be 10 cities in the game");
        for(int turn = 0; turn < 5; turn++){
            if (turn == 4) {
                asserteq_int(city_victory(game), 1, "Player should achieve victory after maintaining 10 cities for 5 turns");
            } else {
                asserteq_int(city_victory(game), 0, "Player should not achieve victory before maintaining 10 cities for 5 turns");
            }
        }
    }
    it("handles random unit deletion and worker strike when gold falls to 0") {
        asserteq_ptr(game->units, NULL, "No units");
        unit_create(COLON, 5, 5, map, game);
        city_create(game, map, 5, 5);
        unit_create(COLON, 6, 5, map, game);
        unit_create(COLON, 7, 5, map, game);
        assert(game->units != NULL, "There should be one unit to sacrifice");
        Unit* unit = map->cases[5][6].unit;
        assert(unit != NULL, "The unit should be placed on the map before gold update");
        Ville* city = city_get_by_position(map, 5, 5);
        game->or_total = 1;
        city->entretien = 2; 
        city->production = 50;
        city->production_tour = 0;
        update_gold(game, map); 
        asserteq_int(list_size(game->units), 1, "One unit left");
        asserteq_int(city->production, 50, "City production shouldn't have been halved yet");
        asserteq_int(game->or_total, 0, "Total gold should be reduced to 0");
        update_gold(game, map);
        asserteq_int(list_size(game->units), 0, "No units left");
        asserteq_int(city->production, 50, "City production shouldn't have been halved yet");
        asserteq_int(game->or_total, 0, "Total gold should be reduced to 0");
        update_gold(game, map);
        asserteq_int(city->production, 25, "City production should be halved during a worker strike");
    }
    it("handles game loss condition when gold is 0 and there are no units to sacrifice for 5 turns") {
        game->or_total = 0;
        tour_sans_prod = 0;
        unit_create(COLON, 5, 5, map, game);
        city_create(game, map, 5, 5);
        Ville* city = city_get_by_position(map, 5, 5);
        city->entretien = 2; 
        city->production = 0;
        city->production_tour = 0;
        game->status = 0; 
        for(int turn = 0; turn < 5; turn++){
            update_gold(game, map);
            if (turn == 4) {
                asserteq_int(tour_sans_prod, 5, "Player should have maintained 0 gold with no units for 5 turns");
                asserteq_int(game->status, 2, "Player should lose the game after maintaining 0 gold with no units for 5 turns");
            } else {
                asserteq_int(game->status, 0, "Player should not lose the game before maintaining 0 gold with no units for 5 turns");
            }
        }
    }
    it("only allows the player to build a muraille if \"maconnerie\" is unlocked"){
        unit_create(COLON, 5, 5, map, game);
        city_create(game, map, 5, 5);
        Ville* city = city_get_by_position(map, 5, 5);
        city->production = 500;
        city_add_project(city, Projet_Muraille);
        assert(city->batiments->muraille == false, "Player should not be able to build a muraille if maconnerie is not unlocked");
        asserteq_int(city->batiments->muraille, false, "Muraille should not be built if maconnerie is not unlocked");
        maconnerie->status = 0; // Unlock maconnerie technology
        city_add_project(city, Projet_Muraille); // Try to build a muraille again
        city_complete_project(game, map, city); // Complete the project to build the muraille
        assert(city->batiments->muraille == true, "Player should be able to build a muraille if maconnerie is unlocked");
    }
    it("science produced by the cities is disregarded when there is no current_tech") {
        game->science_totale = 0; // Reset science total to 0 for the test
        game->current_tech = NULL; // Ensure there is no current technology
        init_tech_tree();
        unit_create(COLON, 5, 5, map, game);
        city_create(game, map, 5, 5);
        Ville* city = city_get_by_position(map, 5, 5);
        city->science_tour = 10; // Set science production to 10
        update_science(game); // Update science which should check for current tech
        asserteq_int(game->science_totale, 0, "Game science total should not increase when there is no current technology");
        game->current_tech = agriculture; // Set a current technology to ensure science is produced again
        update_science(game);
        asserteq_int(game->science_totale, 10, "Game science total should increase by the city's science production when there is a current technology");
    }
    it("increases city science production by 10% if ecriture is unlocked") {
        game->science_totale = 0; // Reset science total to 0 for the test
        init_tech_tree();
        unit_create(COLON, 5, 5, map, game);
        city_create(game, map, 5, 5);
        Ville* city = city_get_by_position(map, 5, 5);
        city->science_tour = 10; // Set science production to 10
        unlock_tech(agriculture,game); // Unlock agriculture to ensure science is produced
        update_science(game); // Update science which should check for ecriture
        asserteq_int(game->science_totale, 10, "Game science total should increase by the city's base science production when ecriture is not unlocked");
        ecriture->status = 0; // Unlock ecriture technology
        update_science(game);
        asserteq_int(game->science_totale, 21, "Game science total should increase by the city's science production plus a 10% bonus from ecriture");
    }
    it("increases city gold production by 10% if commerce is unlocked") {
        game->or_total = 0; // Reset gold total to 0 for the test
        init_tech_tree();
        unit_create(COLON, 5, 5, map, game);
        city_create(game, map, 5, 5);
        Ville* city = city_get_by_position(map, 5, 5);
        city->or_tour = 10; // Set gold production to 10
        update_gold(game, map); // Update gold which should check for commerce
        asserteq_int(game->or_total, 10, "Game gold total should increase by the city's base gold production when commerce is not unlocked");
        commerce->status = 0; // Unlock commerce technology
        asserteq_int(is_unlocked(commerce), 1, "Commerce technology should be unlocked");
        asserteq_int(entretien_cities(game), 0, "City entretien should be 0 for this test");
        asserteq_int(entretient_units(game), 0, "Unit entretien should be 0 for this test");
        update_gold(game,map);
        asserteq_int(game->or_total, 21, "Game gold total should increase by the city's gold production plus a 10% bonus from commerce");
    }
    it("only increases city production if there is a project in progress") {
        game->or_total = 0; // Reset gold total to 0 for the test
        init_tech_tree();
        unit_create(COLON, 5, 5, map, game);
        city_create(game, map, 5, 5);
        Ville* city = city_get_by_position(map, 5, 5);
        city_add_project(city, Projet_Caserne); // Add a project that requires artisanat
        city->production_tour = 10; // Set production to 10
        city_update_all_productions(game, map);
        asserteq_int(city->production, 10, "City production should increase");
        free(city->projet);
        city->projet = NULL; // Remove the project to simulate no project in progress
        city_update_all_productions(game, map);
        asserteq_int(city->production, 10, "City production should not increase if there is no project in progress");
        
    }
    it("keeps the tiles of a neighbour when a city is destroyed") {
        init_map_size(map, 20, 20);
        for (int y = 0; y < 20; y++) {
            for (int x = 0; x < 20; x++) {
                map->cases[y][x].TypeDeTerrain = Plaine;
            }
        }
        unit_create(COLON, 5, 5, map, game);
        city_create(game, map, 5, 5);
        unit_create(COLON, 5, 9, map, game);
        asserteq_int(city_create(game, map, 9, 5), 1);
        Ville* neighbour = city_get_by_position(map, 9, 5);
        asserteq_ptr(city_get_by_position(map, 8, 5), neighbour);
        city_destroy(game, map, city_get_by_position(map, 5, 5));
        asserteq_ptr(city_get_by_position(map, 8, 5), neighbour, "The neighbour should keep its tile");
        asserteq_ptr(city_get_by_position(map, 5, 5), NULL);
    }
}

snow_main();
