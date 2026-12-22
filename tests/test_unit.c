#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include "../src/ressources/list.h"
#include "../src/game/technologies.h"
#include "../src/game/unit.h"
#include <signal.h>
#include "../src/ressources/snow.h"
#include "../src/game/game.h"
#include "../src/game/map.h"
#include "../src/game/barbares.h"

describe(Unit){
    Game* game;
    Map* map;
    Tech* tech_root;
    before_each() {
        game = calloc(1, sizeof(Game));
        game->units = NULL;
        map = calloc(1, sizeof(Map));
        tech_root = NULL;
        generate_map(map, 42);
    }

    after_each() {
        while (game != NULL && game->units != NULL) {
            Unit* unit = *(Unit**)game->units->data;
            free_unit(unit, map, game);
        }
        if (tech_root != NULL) {
            free_from_root(tech_root);
        }
        destroy_map(map);
        destroy_list(game->units);
        game->units = NULL;
        free(map);
        free(game);
    }

    it("creates a unit with the expected parameters") {
        int x = 2;
        int y = 3;
        int result = unit_create(COLON, x, y, map, game);
        assert(result == 1, "unit_create should return 1 on success");
        Unit* unit = map->cases[y][x].unit;
        assertneq_ptr(unit, NULL, "A unit should have been created on the map");
        asserteq_int(type_to_int(unit->type), 0, "The unit type should be Colon");
        asserteq_int(unit->hp,      50, "The unit hp should be 50");
        asserteq_int(unit->attack,  0,  "The unit attack should be 0");
        asserteq_int(unit->defense, 10, "The unit defense should be 10");
        asserteq_int(unit->pm,      1,  "The unit pm should be 1");
        asserteq_int(unit->pm_max,  2,  "The unit pm_max should be 2");
        asserteq_int(unit->x,       x,  "The unit x coordinate should be set correctly");
        asserteq_int(unit->y,       y,  "The unit y coordinate should be set correctly");
        asserteq_int(unit->id,      1,  "The unit id should be set to 1 (the first created unit)");
        asserteq_int(unit->ally,    1,  "The unit ally status should be set to 1 (friendly)");
        free_unit(unit, map, game);
        asserteq_ptr(map->cases[y][x].unit, NULL, "The unit should have been removed from the map");
    }

    it("handles the deletion of a unit correctly") {
        unit_create(GUERRIER, 4, 5, map, game);
        unit_create(GUERRIER, 6, 7, map, game);
        Unit* unit = map->cases[5][4].unit;
        assertneq_ptr(unit, NULL, "A unit should have been created on the map");
        free_unit(unit, map, game);
        asserteq_ptr(map->cases[5][4].unit, NULL, "The unit should have been removed from the map");
        asserteq_int(list_contains(game->units, &unit, sizeof(Unit*)), 0, "The unit should have been removed from the game's unit list");
        asserteq_int(list_contains(game->units, &map->cases[7][6].unit, sizeof(Unit*)), 1, "The unit should not have been removed from the game's unit list");
    }

    it("handles maintenance cost calculation correctly") {
        unit_create(COLON, 1, 1, map, game);
        unit_create(GUERRIER, 2, 2, map, game);
        int entretien = entretient_units(game);
        assert(entretien == 1, "The total entretien cost should be 1 (0 for Colon and 1 for Guerrier)");
            free_unit(map->cases[1][1].unit, map, game);
            entretien = entretient_units(game);
        assert(entretien == 1, "The total entretien cost should still be 1 after removing the Colon unit (only the Guerrier remains)");
            free_unit(map->cases[2][2].unit, map, game);
            entretien = entretient_units(game);
        assert(entretien == 0, "The total entretien cost should be 0 after removing all units");
    }
    it("doesn\'t create a unit out of the map (handles out ouf bounds without crashing)"){
        int a = unit_create(COLON, map->largeur, 1,            map,  game);
        asserteq_int(a, 0,"Shouldn't create a unit out of bounds");
            a = unit_create(COLON, 1,            map->hauteur, map,  game);
        asserteq_int(a, 0,"Shouldn't create a unit out of bounds");
            a = unit_create(COLON, -11,          1,            map,  game);
        asserteq_int(a, 0,"Shouldn't create a unit out of bounds");
            a = unit_create(COLON, 1,            -11,          map,  game);
        asserteq_int(a, 0,"Shouldn't create a unit out of bounds");
            a = unit_create(COLON, 0,            0,            NULL, NULL);
        asserteq_int(a, 0,"Shouldn't create a unit with NULL parameters");
        asserteq_ptr(game->units,NULL,"The game shouldn\'t haveany units in memory");
    }
    it("doesn\'t create a unit if the type is invalid"){
        int a = unit_create(-1, 1, 1, map, game);
        asserteq_int(a, 0,"Shouldn't create a unit with an invalid type");
            a = unit_create(NB_UNIT_TYPES, 1, 1, map, game);
        asserteq_int(a, 0,"Shouldn't create a unit with an invalid type");
        asserteq_ptr(game->units,NULL,"The game shouldn\'t haveany units in memory");
    }
    it("doesn\'t create a unit on an occupied tile"){
        unit_create(COLON, 2, 2, map, game);
        int a = unit_create(GUERRIER, 2, 2, map, game);
        asserteq_int(a, 0,"Shouldn't create a unit on an occupied tile");
        asserteq_int(map->cases[2][2].unit->type, COLON, "The original unit should still be on the tile");
        asserteq_int(list_size(game->units), 1, "There should only be one unit in the game");
    }
    it("increases the pm of units when equitation is unlocked"){
        tech_root = init_tech_tree();
        unit_create(COLON, 1, 1, map, game);
        game->science_totale = 500;
        unlock_tech(equitation, game);
        unit_create(GUERRIER, 2, 2, map, game);
        Unit* colon = map->cases[1][1].unit;
        Unit* guerrier = map->cases[2][2].unit;
        asserteq_int(guerrier->pm, 3, "The Guerrier unit should have its pm increased to 3");
        asserteq_int(guerrier->pm_max, 4, "The Guerrier unit should have its pm_max increased to 4");
        asserteq_int(colon->pm, 2, "The Colon unit should have its pm increased to 2");
        asserteq_int(colon->pm_max, 3, "The Colon unit should have its pm_max increased to 3");
        
    }
    it("restores the pm bonus of equitation at each turn"){
        tech_root = init_tech_tree();
        unit_create(GUERRIER, 2, 2, map, game);
        game->science_totale = 500;
        unlock_tech(equitation, game);
        Unit* guerrier = map->cases[2][2].unit;
        guerrier->pm = 0;
        max_barbarians = 0;
        game_next_turn(game, map);
        asserteq_int(guerrier->pm, 4, "The Guerrier should get its 4 pm back, including the equitation bonus");
    }
}

snow_main();
