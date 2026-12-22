#include "../src/game/barbares.h"
#include "../src/game/unit.h"
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include "../src/ressources/snow.h"
#include <string.h>

describe(Barbares){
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
        for (int y = 0; y < map->hauteur; y++) {
            for (int x = 0; x < map->largeur; x++) {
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
    it("creates a camp at a random free location") {
        int initial_camp_count = game->nb_camp_en_vie;
        create_random_camp(map, game);
        asserteq_int(game->nb_camp_en_vie, initial_camp_count + 1, "A new camp should be created");
    }
    it("handles battles against a unit correctly") {
        unit_create(GUERRIER, 5, 5, map, game);
        create_camp(6, 5, map, game);
        create_barbare(map->cases[5][6].camp, map, game);
        Unit* barbare = map->cases[5][6].unit;
        asserteq_int(barbare->hp, 40, "Barbarian should start with 40 HP");
        fightclub(5, 5, 6, 5, map, game);
        asserteq_int(barbare->hp, 28, "Barbarian should have 28 HP after being attacked by a warrior with 15 attack and 1 defense");
        fightclub(5, 5, 6, 5, map, game);
        asserteq_int(barbare->hp, 16, "Barbarian should have 16 HP after being attacked again");
        fightclub(5, 5, 6, 5, map, game);
        fightclub(5, 5, 6, 5, map, game);
        asserteq_ptr(map->cases[5][6].unit, NULL, "Barbarian should be dead and removed from the map");
    }
    it("handles battles against a city correctly") {
        unit_create(COLON, 5, 5, map, game);
        city_create(game, map, 5, 5);
        Ville* city = map->cases[5][5].ville;
        city->defense = 10;
        city->hp = 10; // Set initial health
        create_camp(6, 5, map, game);
        create_barbare(map->cases[5][6].camp, map, game);
        fightclub(6, 5, 5, 5, map, game);
        asserteq_ptr(map->cases[5][5].ville, NULL, "City should be destroyed and removed from the map");
    }
    it("doesn\'t allow an ally to attack a city") {
        unit_create(COLON, 5, 5, map, game);
        city_create(game, map, 5, 5);
        Ville* city = map->cases[5][5].ville;
        city->defense = 10;
        city->hp = 10; // Set initial health
        create_camp(6, 5, map, game);
        create_barbare(map->cases[5][6].camp, map, game);
        map->cases[5][6].unit->ally = 1; // Make the barbarian an ally
        fightclub(6, 5, 5, 5, map, game);
        asserteq_int(city->hp, 10, "City should still have 10 HP after being attacked by an allied unit");
        asserteq_ptr(map->cases[5][5].ville, city, "City should not be destroyed and should still be on the map");
    }
    it("creates a barbare with correct stats") {
        create_camp(5, 5, map, game);
        create_barbare(map->cases[5][5].camp, map, game);
        Unit* barbare = map->cases[5][5].unit;
        asserteq_int(barbare->hp, 40, "Barbarian should have 40 HP");
        asserteq_int(barbare->attack, 15, "Barbarian should have 15 attack");
        asserteq_int(barbare->defense, 3, "Barbarian should have 1 defense");
        asserteq_int(barbare->pm, 3, "Barbarian should have 3 movement points");
        asserteq_int(barbare->pm_max, 3, "Barbarian should have a maximum of 3 movement points");
    }
    it("leads barbarians toward nearest target") {
        create_camp(5, 5, map, game);
        create_barbare(map->cases[5][5].camp, map, game);
        Unit* barbare = map->cases[5][5].unit;
        unit_create(COLON, 10, 10, map, game);
        int a= city_create(game, map, 10, 10);
        asserteq_int(a, 1, "City should be created successfully");
        Point* target = Find_target_barbare(game, barbare, map);
        asserteq_int(target->x, 10, "Barbarian should move towards the city");
        asserteq_int(target->y, 10, "Barbarian should move towards the city");
        dirige_barbare(barbare, map, game);
        assertneq_int(barbare->x, 5, "Barbarian should move one step towards the city");
        assertneq_int(barbare->y, 5, "Barbarian should move one step towards the city");
        free(target);
    }
    it("attacks the nearest target when adjacent") {
        create_camp(5, 5, map, game);
        create_barbare(map->cases[5][5].camp, map, game);
        Unit* barbare = map->cases[5][5].unit;
        unit_create(GUERRIER, 6, 5, map, game);
        action_barbares(map, game);
        Unit* defender = map->cases[5][6].unit;
        asserteq_int(list_size(game->units), 2, "There should still be two units on the map");
        assertneq_ptr(defender, barbare, "Barbarian should attack but not kill the target");
        
    }
    it("only picks valid free cases and stops when there is none left") {
        init_map_size(map, 2, 2);
        for (int y = 0; y < 2; y++) {
            for (int x = 0; x < 2; x++) {
                map->cases[y][x].TypeDeTerrain = Plaine;
            }
        }
        initialise_barbares(map, 10, game);
        asserteq_int(game->nb_camp_en_vie, 4, "There should be exactly one camp per case");
        for (int y = 0; y < 2; y++) {
            for (int x = 0; x < 2; x++) {
                assertneq_ptr(map->cases[y][x].camp, NULL, "Every case should hold a camp");
            }
        }
    }
}

snow_main();
