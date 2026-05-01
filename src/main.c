<<<<<<< HEAD
#include <ncurses.h>
#include <locale.h>

#include "game/map.h"
#include "game/client/render.h"
#include "game/client/input.h"
#include "game/client/ncurses_init.h"
#include "game/client/render/camera.h"

typedef struct {
    int dx;
    int dy;
    Terrain terrain;
} BiomePlacement;

void render_frame(Map *map, int x, int y) {
    clear();

    DrawMap(map->TypeDeTerrain);

    bool has_above_hex = (y >= 2);
    Terrain t_above = has_above_hex ? map->TypeDeTerrain[y - 2][x] : Plaine;

    draw_cursor(x, y, map->TypeDeTerrain[y][x], t_above, has_above_hex);

    refresh();

    DrawTopUi();
    DrawRightUi();
    DrawBottomUi();
    DrawUnitUI(x, y);

}

static void apply_biomes(Map *map, int cx, int cy) {
    const BiomePlacement biomes[] = {
        {0, 0, Eau}, {1, 0, Eau}, {-1, 0, Eau}, {0, 1, Eau}, {0, -1, Eau},
        {1, 1, Eau}, {-1, -1, Eau}, {-1, 1, Eau}, {1, -1, Eau},

        {2, 0, Plaine}, {3, 0, Plaine}, {4, 0, Plaine},
        {2, 1, Plaine}, {3, 1, Plaine}, {4, 1, Plaine},
        {2, -1, Plaine}, {3, -1, Plaine}, {4, -1, Plaine},
        {5, 0, Plaine}, {5, 1, Plaine}, {5, -1, Plaine},

        {0, 2, Foret}, {1, 2, Foret}, {-1, 2, Foret},
        {0, 3, Foret}, {1, 3, Foret}, {-1, 3, Foret},
        {0, 4, Foret}, {1, 4, Foret}, {-1, 4, Foret},
        {0, 5, Foret}, {1, 5, Foret}, {-1, 5, Foret},

        {0, -2, Montagne}, {1, -2, Montagne}, {-1, -2, Montagne},
        {0, -3, Montagne}, {1, -3, Montagne}, {-1, -3, Montagne},
        {0, -4, Montagne}, {1, -4, Montagne}, {-1, -4, Montagne},
        {0, -5, Montagne}, {1, -5, Montagne}, {-1, -5, Montagne},

        {2, 2, Desert}, {3, 2, Desert}, {4, 2, Desert},
        {2, 3, Desert}, {3, 3, Desert}, {4, 3, Desert},
        {2, 4, Desert}, {3, 4, Desert}, {4, 4, Desert},
        {5, 2, Desert}, {5, 3, Desert}, {5, 4, Desert},

        {-2, -2, Toundra}, {-3, -2, Toundra}, {-4, -2, Toundra},
        {-2, -3, Toundra}, {-3, -3, Toundra}, {-4, -3, Toundra},
        {-2, -4, Toundra}, {-3, -4, Toundra}, {-4, -4, Toundra},
        {-5, -2, Toundra}, {-5, -3, Toundra}, {-5, -4, Toundra}
    };

    int n = sizeof(biomes) / sizeof(biomes[0]);

    for (int i = 0; i < n; i++) {
        int bx = cx + biomes[i].dx;
        int by = cy + biomes[i].dy;

        if (bx >= 0 && bx < Largeur && by >= 0 && by < Hauteur) {
            map->TypeDeTerrain[by][bx] = biomes[i].terrain;
        }
    }
}

int main() {
    setlocale(LC_ALL, "");

    init_ncurses();
    ComputeLayout();
    InitUI();

    Map map;
    generate_map(&map);

    int x = Largeur / 2;
    int y = Hauteur / 2;

    apply_biomes(&map, x, y);

    CameraCenter(x, y);

    timeout(50);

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

        if (handle_input(ch, &x, &y)) {
            render_frame(&map, x, y);
            break;
        }

        render_frame(&map, x, y);
    }

    end_ncurses();
    return 0;
=======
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


void render_frame(Map *map, int x, int y, Game* game) {
    erase();
    wnoutrefresh(stdscr);

    DrawTopUi(game);
    DrawRightUi();
    DrawBottomUi();

    if (currentState == STATE_TECH) {
        DrawTechTree(cameraxTech, camerayTech);
        wnoutrefresh(tech_tree);
    } 
    else {
        DrawBackground();
        DrawMap(map);

        bool has_above_hex = (y >= 2);
        Terrain t_above = has_above_hex ? map->cases[y - 2][x].TypeDeTerrain : Plaine;

        if (currentState == STATE_MOVE || currentState == STATE_UNIT_MENU) {
            if (selectedUnitY != -1 && selectedUnitX != -1 &&
                map->cases[selectedUnitY][selectedUnitX].unit != NULL) {
                HighlightAccessibleCases(
                    map,
                    selectedUnitX,
                    selectedUnitY,
                    map->cases[selectedUnitY][selectedUnitX].unit->move_points
                );
            }
        } 
        else if (map->cases[y][x].unit != NULL) {
            HighlightAccessibleCases(
                map,
                x,
                y,
                map->cases[y][x].unit->move_points
            );
        }

        draw_cursor(
            x,
            y,
            map->cases[y][x].TypeDeTerrain,
            t_above,
            has_above_hex
        );

        DrawUnitUI(x, y, map);

        wnoutrefresh(map_win);
        wnoutrefresh(unit_win);
    }

    wnoutrefresh(top_ui);
    wnoutrefresh(right_ui);
    wnoutrefresh(bottom_ui);

    doupdate();
}

void placecityunit(Map* map, Game* game) {
    int max_units = 50;
    int max_villes = 50;
    
    game->units = malloc(sizeof(Unit) * max_units);
    game->ville = malloc(sizeof(Ville) * max_villes);
    game->nb_ville = max_villes;

    int cur_unit = 0;
    int cur_ville = 0;
    
    int center_x = Largeur / 2;
    int center_y = Hauteur / 2;

    // On parcourt la carte et on en place au hasard (plus de probabilité au centre)
    for (int y = 0; y < Hauteur; y++) {
        for (int x = 0; x < Largeur; x++) {
            // Placement possible sur les cases franchissables (pas d'eau ou de montagne)
            if (map->cases[y][x].TypeDeTerrain != Eau && map->cases[y][x].TypeDeTerrain != Montagne && map->cases[y][x].unit == NULL && map->cases[y][x].ville == NULL) {
                
                int dist_x = abs(x - center_x);
                int dist_y = abs(y - center_y);
                int dist = dist_x + dist_y;
                
                // Très forte probabilité de placer autour du centre (dist < 8)
                int prob_unit = (dist < 8) ? 3 : 30;
                int prob_ville = (dist < 8) ? 4 : 40;

                if (cur_unit < max_units && rand() % prob_unit == 0) {
                    Unit* u = &game->units[cur_unit];
                    u->id = cur_unit;
                    u->type = (rand() % 4 == 0) ? COLON : GUERRIER; // 1 chance sur 4 d'avoir un Colon
                    snprintf(u->name, 32, "%s %d", UNIT_DATA_DICT[u->type].name, cur_unit);
                    u->hp = UNIT_DATA_DICT[u->type].max_hp;
                    u->attack = UNIT_DATA_DICT[u->type].attack;
                    u->defense = UNIT_DATA_DICT[u->type].defense;
                    u->move_points = UNIT_DATA_DICT[u->type].move_points;
                    u->ally = (rand() % 2 == 0) ? 1 : 0; // Parfois allié, parfois ennemi
                    u->x = x;
                    u->y = y;
                    map->cases[y][x].unit = u;
                    cur_unit++;
                }
                else if (cur_ville < max_villes && rand() % prob_ville == 0) {
                    Ville* v = &game->ville[cur_ville];
                    v->id = cur_ville;
                    snprintf(v->name, 32, "Ville %d", cur_ville);
                    v->hp = 200;
                    v->defense = 15;
                    v->population = 1 + rand() % 5;
                    v->food_total = 0;
                    v->food_tour = 2;
                    v->production_tour = 2;
                    v->science_tour = 1;
                    v->or_tour = 5;
                    map->cases[y][x].ville = v;
                    cur_ville++;
                }
            }
        }
    }
    
    // Si on n'a pas tout rempli (au cas où), on ajuste le compteur global
    game->nb_ville = cur_ville;
}

int main() {
    Game game;
    game_init(&game);
    setlocale(LC_ALL, "");

    init_ncurses();
    ComputeLayout();
    InitUI();
    init_tech_tree();

    Map map;
    generate_map(&map, 32);

    placecityunit(&map, &game);

    int x = Largeur / 2;
    int y = Hauteur / 2;


    CameraCenter(x, y);

    timeout(50);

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

        if (handle_input(ch, &x, &y, &map)) {
            //render_frame(&map, x, y, root);
            break;
        }

        render_frame(&map, x, y, &game);
    }

    end_ncurses();
    return 0;
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
}