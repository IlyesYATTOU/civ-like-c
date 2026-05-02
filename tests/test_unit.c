#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include "../src/ressources/list.h"
#include "../src/game/technologies.h"
#include "../src/game/unit.h"
#include <signal.h>
#include "../snow/snow.h"
#include "../src/game/game.h"
#include "../src/game/map.h"

describe(Unit){
    Game* game;
    Map* map;
    before_each() {
        game = calloc(1, sizeof(Game));
        map = calloc(1, sizeof(Map));
        generate_map(map, 42);
    }

    after_each() {
        destroy_map(map);
        destroy_list(game->units);
        free(game);
    }

    it("creates a unit with the expected parameters") {
        int x = 2;
        int y = 3;
        int result = unit_create(UNIT_COLON, x, y, map, game);
        assert(result == 1, "unit_create should return 1 on success");
        Unit* unit = map->cases[y][x].unit;
        assert(unit != NULL, "A unit should have been created on the map");
        assert(unit->type == Colon, "The unit type should be Colon");
        assert(unit->hp == 50, "The unit hp should be 50");
        assert(unit->attack == 0, "The unit attack should be 0");
        assert(unit->defense == 10, "The unit defense should be 10");
        assert(unit->pm == 1, "The unit pm should be 1");
        assert(unit->pm_max == 2, "The unit pm_max should be 2");
        assert(unit->x == x, "The unit x coordinate should be set correctly");
        assert(unit->y == y, "The unit y coordinate should be set correctly");
        assert(unit->id == 1, "The unit id should be set to 1 (the first created unit)");
        assert(unit->ally == 1, "The unit ally status should be set to 1 (friendly)");
        free_unit(unit, map, game);
        assert(map->cases[y][x].unit == NULL, "The unit should have been removed from the map");
    }
}

snow_main();