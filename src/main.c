#include <ncurses.h>
#include <locale.h>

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


static void cleanup_game_state(Map* map, Game* game, Tech* tech_root) {
    if (map != NULL && game != NULL) {
        for (List* l = game->units; l != NULL; ) {
            List* next = l->next;
            Unit* unit = *(Unit**)l->data;
            free_unit(unit, map, game);
            l = next;
        }

        for (List* l = game->villes; l != NULL; ) {
            List* next = l->next;
            Ville* city = *(Ville**)l->data;
            city_destroy(game, map, city);
            l = next;
        }
    }

    if (tech_root != NULL) {
        free_from_root(tech_root);
    }
}


void render_frame(Map *map, int x, int y, Game* game) {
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

        if (currentState == STATE_MOVE) {
            DrawMoveOverlay(x, y, x, y, map);
        }
        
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
    wnoutrefresh(right_ui);
    wnoutrefresh(bottom_ui);

    doupdate();
}

static int find_spawn_tile(Map* map, int* out_x, int* out_y) {
    for (int y = 0; y < Hauteur; y++) {
        for (int x = 0; x < Largeur; x++) {
            if (map->cases[y][x].TypeDeTerrain != Eau) {
                *out_x = x;
                *out_y = y;
                return 1;
            }
        }
    }
    return 0;
}

static void setup_initial_state(Map* map, Game* game) {
    int city_x = 0;
    int city_y = 0;

    if (find_spawn_tile(map, &city_x, &city_y)) {
        if (unit_create(COLON, city_x, city_y, map, game)) {
            Unit* colon = map->cases[city_y][city_x].unit;
            if (colon != NULL) {
                if (city_create(game, map, city_y, city_x)) {
                    free_unit(colon, map, game);
                } else {
                    free_unit(colon, map, game);
                }
            }
        }
    }

    for (int y = 0; y < Hauteur; y++) {
        for (int x = 0; x < Largeur; x++) {
            if (x == city_x && y == city_y) {
                continue;
            }
            if (map->cases[y][x].TypeDeTerrain != Eau) {
                unit_create(GUERRIER, x, y, map, game);
                break;
            }
        }
        if (map->cases[city_y][city_x].unit != NULL) break;
    }
    
    // Create an enemy unit (red)
    for (int y = 0; y < Hauteur; y++) {
        for (int x = 0; x < Largeur; x++) {
            if ((x == city_x && y == city_y) || map->cases[y][x].unit != NULL) {
                continue;
            }
            if (map->cases[y][x].TypeDeTerrain != Eau) {
                if (unit_create(GUERRIER, x, y, map, game)) {
                    // Make this unit an enemy
                    map->cases[y][x].unit->ally = 0;
                    return;
                }
            }
        }
    }
}

int main() {
    Game game;
    game_init(&game);
    setlocale(LC_ALL, "");

    init_ncurses();
    ComputeLayout();
    InitUI();
    Tech* tech_root = init_tech_tree();

    Map map;
    generate_map(&map, 32);

    MenuChoice choice = RenderMenuDemarrage();

    switch (choice) {
        case NewGame:
            setup_initial_state(&map, &game);
            break; // Continuer le lancement du jeu
        case LoadGame:
            load_game(&game,&map, "save.csv");
            break; 
        case Options:
            break; // TODO: Implémenter les options
        case Exit:
            cleanup_game_state(&map, &game, tech_root);
            return 0; // Quitter le jeu
    }

    int x = Largeur / 2;
    int y = Hauteur / 2;

    if (choice == NewGame) {
        unit_create(COLON, x, y, &map, &game);

        // --- SHOWCASE DE LA VILLE AVANCEE ---
        city_create(&game, &map, y, x);
        map.cases[y][x].ville->population = 17; // Augmente la population pour faire grossir la ville
        city_update_all_sizes(&game, &map); // Met à jour la taille de la ville en fonction de sa population
        map.cases[y][x].ville->population = 0; // Augmente la population pour faire grossir la ville
        game.science_totale = 500;
        unit_create(GUERRIER, x + 10, y, &map, &game); // Ajoute une unité pour montrer les unités à côté de la ville

        // On pose quelques unités autour pour l'exemple
        if (x + 1 < Largeur) unit_create(GUERRIER, x + 1, y, &map, &game);
        if (x - 1 >= 0) unit_create(COLON, x - 1, y, &map, &game);
        // -------------------------------------
    }
    
    CameraCenter(x, y);



    timeout(1);// 1ms de timeout pour getch, pour permettre un rafraichissement régulier même sans input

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
            //render_frame(&map, x, y, root);
            break;
        }

        render_frame(&map, x, y, &game);
    }

    cleanup_game_state(&map, &game, tech_root);
    end_ncurses();
    return 0;
}
