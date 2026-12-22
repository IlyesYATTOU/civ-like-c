#include <ncurses.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>

#include "game/map.h"
#include "game/client/render.h"
#include "game/client/render/deplacement.h"
#include "game/client/input.h"
#include "game/client/ncurses_init.h"
#include "game/client/render/camera.h"
#include "game/client/gamestate.h"
#include "game/technologies.h"
#include "game/game.h"
#include "game/cities.h"
#include "game/unit.h"
#include "game/sauvegarde.h"
#include "game/initial_state.h"
#include "launch.h"
#ifndef SANS_SDL
#include "game/sdl/main.h"
#endif

static void cleanup_game_state(Map* map, Game* game, Tech* tech_root) {
    game_clear(game, map);
    free_from_root(tech_root);
}

static void render_frame(Map *map, int x, int y, Game* game) {
    DrawTopUi(game);
    DrawBottomUi();

    if (currentState == STATE_TECH) {
        current_tech = game->current_tech;
        DrawTechTree(cameraxTech, camerayTech, game, tech_menu_selected);
        wnoutrefresh(tech_tree);
    } 
    else {
        DrawBackground();
        DrawMap(map);

        bool has_above_hex = (y >= 2);
        Terrain t_above = has_above_hex ? map->cases[y - 2][x].TypeDeTerrain : Plaine;

        draw_cursor(
            x,
            y,
            map->cases[y][x].TypeDeTerrain,
            t_above,
            has_above_hex,
            map
        );

        DrawUnitUI(x, y, map);
        if (currentState == STATE_CITY_MENU && selectedCityX >= 0 && selectedCityY >= 0) {
            DrawCityUi(selectedCityX, selectedCityY, map);
        }

        wnoutrefresh(map_win);
        wnoutrefresh(unit_win);
        if (currentState == STATE_CITY_MENU) {
            wnoutrefresh(city_win);
        }


        if (currentState == STATE_MOVE && selectedUnitX >= 0 && selectedUnitY >= 0) {
            DrawMoveOverlay(selectedUnitX,selectedUnitY,x,y,map);
            HighlightAccessibleCases(map, selectedUnitX, selectedUnitY, map->cases[selectedUnitY][selectedUnitX].unit->pm);
            draw_cursor(x, y, map->cases[y][x].TypeDeTerrain, t_above, has_above_hex, map);
        }
        wnoutrefresh(map_win);
    }
    if (currentState == STATE_CREATEUNIT_MENU) {
        DrawUnitCreationMenu();
        wnoutrefresh(createunit_win);
    }
    if (currentState == STATE_BUILDING_MENU) {
        DrawBuildingMenu();
        wnoutrefresh(createunit_win);
    }
    wnoutrefresh(top_ui);
    wnoutrefresh(bottom_ui);

    doupdate();
}

static int run_cli_game(const LaunchConfig* config) {
    Game game;
    game_init(&game);
    setlocale(LC_ALL, "");

    max_turn = config->turns;
    max_barbarians = config->barbarians;

    Map map;
    map.hauteur = 0;
    map.largeur = 0;
    if (!init_map_size(&map, config->height, config->width)) {
        return 1;
    }

    srand(config->seed);
    generate_map(&map, (int)config->seed);

    int x = 0;
    int y = 0;
    setup_initial_state(&map, &game, config->barbarians, &x, &y);

    init_ncurses();
    ComputeLayout();
    InitUI();
    Tech* tech_root = init_tech_tree();

    MenuChoice choice = RenderMenuDemarrage();

    switch (choice) {
        case NewGame:
            break; // Continuer le lancement du jeu
        case LoadGame:
            if (!load_game(&game,&map, "save.csv")) {
                cleanup_game_state(&map, &game, tech_root);
                end_ncurses();
                fprintf(stderr, "Impossible de charger la sauvegarde save.csv\n");
                return 1;
            }
            // La carte chargée peut être plus petite : on replace le curseur sur une ville
            x = 0;
            y = 0;
            if (game.villes != NULL) {
                Ville* city = *(Ville**)game.villes->data;
                x = city->x;
                y = city->y;
            }
            break;
        case Options:
            break; // TODO: Implémenter les options
        case Exit:
            cleanup_game_state(&map, &game, tech_root);
            end_ncurses();
            return 0; // Quitter le jeu
    }

    CameraCenter(x, y);

    timeout(30); // getch rend la main au bout de 30 ms, pour rafraichir l'écran même sans touche

    while (1) {
        int ch = getch();

        if (ch == KEY_RESIZE) {
            endwin();
            refresh();
            erase();
            ComputeLayout();
            InitUI();
            continue;
        }

        if (handle_input(ch, &x, &y, &map, &game)) {
            break;
        }

        render_frame(&map, x, y, &game);
    }

    cleanup_game_state(&map, &game, tech_root);
    end_ncurses();
    return 0;
}

int main(int argc, char* argv[]) {
    LaunchConfig config;
    LaunchParseResult result = launch_parse_args(argc, argv, &config);

    if (result == LAUNCH_PARSE_HELP) {
        launch_print_help(argv[0]);
        return 0;
    }

    if (result == LAUNCH_PARSE_INVALID) {
        launch_print_help(argv[0]);
        return 1;
    }

    printf("Seed used: %u\n", config.seed);

    if (config.mode == LAUNCH_MODE_SDL) {
#ifdef SANS_SDL
        fprintf(stderr, "Cette version a ete compilee sans SDL : utilisez --mode cli\n");
        return 1;
#else
        return run_sdl_game(&config);
#endif
    }

    return run_cli_game(&config);
}
