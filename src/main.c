#include <ncurses.h>
#include <locale.h>

#include "game/map.h"
#include "game/client/render.h"
#include "game/client/input.h"
#include "game/client/ncurses_init.h"
#include "game/client/render/camera.h"
#include "game/technologies.h"

typedef struct {
    int dx;
    int dy;
    Terrain terrain;
} BiomePlacement;

void render_frame(Map *map, int x, int y, Tech* root) {
    clear();

    DrawMap(map->TypeDeTerrain);

    bool has_above_hex = (y >= 2);
    Terrain t_above = has_above_hex ? map->TypeDeTerrain[y - 2][x] : Plaine;

    draw_cursor(x, y, map->TypeDeTerrain[y][x], t_above, has_above_hex);

    refresh();

    DrawTechTree(root);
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
    Tech* root = init_tech_tree();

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
            render_frame(&map, x, y, root);
            break;
        }

        render_frame(&map, x, y, root);
    }

    end_ncurses();
    return 0;
}