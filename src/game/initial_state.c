#include "initial_state.h"

#include <stdlib.h>

#include "map.h"
#include "unit.h"
#include "cities.h"
#include "barbares.h"

static int find_spawn_tile(Map* map, int* out_x, int* out_y) {
    int land_count = 0;
    int map_height = map->hauteur;
    int map_width = map->largeur;

    for (int y = 0; y < map_height; y++) {
        for (int x = 0; x < map_width; x++) {
            if (map->cases[y][x].TypeDeTerrain == Plaine) {
                land_count++;
            }
        }
    }

    if (land_count == 0) {
        return 0;
    }

    int target = rand() % land_count;
    int current = 0;

    for (int y = 0; y < map_height; y++) {
        for (int x = 0; x < map_width; x++) {
            if (map->cases[y][x].TypeDeTerrain == Plaine) {
                if (current == target) {
                    *out_x = x;
                    *out_y = y;
                    return 1;
                }
                current++;
            }
        }
    }

    return 0;
}

void setup_initial_state(Map* map, Game* game, int barbarians_count, int* out_x, int* out_y) {
    int spawn_x = 0;
    int spawn_y = 0;

    if (find_spawn_tile(map, &spawn_x, &spawn_y)) {
        unit_create(COLON, spawn_x, spawn_y, map, game);
        city_create(game, map, spawn_y, spawn_x);
        unit_create(GUERRIER, spawn_x, spawn_y, map, game);

        if (out_x != NULL) {
            *out_x = spawn_x;
        }
        if (out_y != NULL) {
            *out_y = spawn_y;
        }
    }

    initialise_barbares(map, barbarians_count, game);
}