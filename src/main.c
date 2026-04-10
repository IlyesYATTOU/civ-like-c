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


int main() {
    setlocale(LC_ALL, "");
    init_ncurses();
    ComputeLayout();

    Map map;
    generate_map(&map);

    int x = Largeur / 2;
    int y = Hauteur / 2;

    // Placement manuel pour avoir de chaque biome autour du point de départ
    const BiomePlacement biomes[] = {
        // --- Centre : Eau ---
        {0, 0, Eau}, {1, 0, Eau}, {-1, 0, Eau}, {0, 1, Eau}, {0, -1, Eau}, {1, 1, Eau}, {-1, -1, Eau}, {-1, 1, Eau}, {1, -1, Eau},
        // --- Droite : Plaine ---
        {2, 0, Plaine}, {3, 0, Plaine}, {4, 0, Plaine}, {2, 1, Plaine}, {3, 1, Plaine}, {4, 1, Plaine}, {2, -1, Plaine}, {3, -1, Plaine}, {4, -1, Plaine}, {5, 0, Plaine}, {5, 1, Plaine}, {5, -1, Plaine},
        // --- Bas : Forêt ---
        {0, 2, Foret}, {1, 2, Foret}, {-1, 2, Foret}, {0, 3, Foret}, {1, 3, Foret}, {-1, 3, Foret}, {0, 4, Foret}, {1, 4, Foret}, {-1, 4, Foret}, {0, 5, Foret}, {1, 5, Foret}, {-1, 5, Foret},
        // --- Haut : Montagne ---
        {0, -2, Montagne}, {1, -2, Montagne}, {-1, -2, Montagne}, {0, -3, Montagne}, {1, -3, Montagne}, {-1, -3, Montagne}, {0, -4, Montagne}, {1, -4, Montagne}, {-1, -4, Montagne}, {0, -5, Montagne}, {1, -5, Montagne}, {-1, -5, Montagne},
        // --- Bas-Droite : Désert ---
        {2, 2, Desert}, {3, 2, Desert}, {4, 2, Desert}, {2, 3, Desert}, {3, 3, Desert}, {4, 3, Desert}, {2, 4, Desert}, {3, 4, Desert}, {4, 4, Desert}, {5, 2, Desert}, {5, 3, Desert}, {5, 4, Desert},
        // --- Haut-Gauche : Toundra ---
        {-2, -2, Toundra}, {-3, -2, Toundra}, {-4, -2, Toundra}, {-2, -3, Toundra}, {-3, -3, Toundra}, {-4, -3, Toundra}, {-2, -4, Toundra}, {-3, -4, Toundra}, {-4, -4, Toundra}, {-5, -2, Toundra}, {-5, -3, Toundra}, {-5, -4, Toundra}
    };
    int num_biomes = sizeof(biomes) / sizeof(biomes[0]);
    for (int i = 0; i < num_biomes; i++) {
        int bx = x + biomes[i].dx;
        int by = y + biomes[i].dy;
        if (bx >= 0 && bx < Largeur && by >= 0 && by < Hauteur) {
            map.TypeDeTerrain[by][bx] = biomes[i].terrain;
        }
    }

    CameraCenter(x, y);

    timeout(50);

    while (1) {
        int ch = getch();

        // ===== RESIZE =====
        if (ch == KEY_RESIZE) {
            endwin();
            refresh();
            erase();
            ComputeLayout();
        }// ===== CLAVIER =====
        else {
            if (handle_input(ch, &x, &y))
                break;
        }

        // ===== RENDER =====
        erase();
        draw_background();

        DrawMap(map.TypeDeTerrain);
        bool has_above_hex = (y >= 2);
        Terrain t_above = has_above_hex ? map.TypeDeTerrain[y - 2][x] : Plaine;
        draw_cursor(x, y, map.TypeDeTerrain[y][x], t_above, has_above_hex);

        DrawTopUi();
        draw_right_ui();
        DrawBottomUi();
        DrawUnitUI(x, y);

        refresh();
    }

    end_ncurses();
    return 0;
}
