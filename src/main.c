#include <ncurses.h>
#include "game/map.h"
#include "game/client/render.h"
#include "game/client/input.h"
#include "game/client/ncurses_init.h"
#include "game/client/camera.h"

typedef struct {
    int dx;
    int dy;
    Terrain terrain;
} BiomePlacement;

int main() {
    init_ncurses();
    ComputeLayout();

    camera_set_viewport((MAP_WIDTH / HEX_COL_STEP), (MAP_HEIGHT / HEX_ROW_STEP));

    Map map;
    generate_map(&map);
    int x = Largeur / 2;
    int y = Hauteur / 2;

    // Placement manuel d'un grand nombre de biomes autour du centre.
    const BiomePlacement biomes[] = {
        { 0, 0, Eau }, { 1, 0, Eau }, { -1, 0, Eau }, { 0, 1, Eau }, { 0, -1, Eau },
        { 1, 1, Eau }, { -1, -1, Eau }, { 2, 0, Eau }, { -2, 0, Eau },

        { -4, -4, Toundra }, { -3, -4, Toundra }, { -2, -4, Toundra }, { -1, -4, Toundra },
        { -4, -3, Toundra }, { -3, -3, Toundra }, { -2, -3, Toundra }, { -1, -3, Toundra },
        { -4, -2, Toundra }, { -3, -2, Toundra }, { -2, -2, Toundra }, { -1, -2, Toundra },
        { -5, -3, Toundra }, { -5, -2, Toundra }, { -5, -1, Toundra },

        { 2, -5, Desert }, { 3, -5, Desert }, { 4, -5, Desert }, { 5, -5, Desert },
        { 2, -4, Desert }, { 3, -4, Desert }, { 4, -4, Desert }, { 5, -4, Desert },
        { 2, -3, Desert }, { 3, -3, Desert }, { 4, -3, Desert }, { 5, -3, Desert },
        { 6, -4, Desert }, { 6, -3, Desert }, { 6, -2, Desert },

        { -6, 1, Foret }, { -5, 1, Foret }, { -4, 1, Foret }, { -3, 1, Foret }, { -2, 1, Foret },
        { -6, 2, Foret }, { -5, 2, Foret }, { -4, 2, Foret }, { -3, 2, Foret }, { -2, 2, Foret },
        { -6, 3, Foret }, { -5, 3, Foret }, { -4, 3, Foret }, { -3, 3, Foret }, { -2, 3, Foret },
        { -5, 4, Foret }, { -4, 4, Foret }, { -3, 4, Foret },

        { 2, 2, Plaine }, { 3, 2, Plaine }, { 4, 2, Plaine }, { 5, 2, Plaine }, { 6, 2, Plaine },
        { 2, 3, Plaine }, { 3, 3, Plaine }, { 4, 3, Plaine }, { 5, 3, Plaine }, { 6, 3, Plaine },
        { 2, 4, Plaine }, { 3, 4, Plaine }, { 4, 4, Plaine }, { 5, 4, Plaine }, { 6, 4, Plaine },
        { 3, 5, Plaine }, { 4, 5, Plaine }, { 5, 5, Plaine },

        { -1, 2, Montagne }, { 0, 2, Montagne }, { 1, 2, Montagne },
        { -1, 3, Montagne }, { 0, 3, Montagne }, { 1, 3, Montagne },
        { -1, 4, Montagne }, { 0, 4, Montagne }, { 1, 4, Montagne },
        { 2, 1, Montagne }, { 3, 1, Montagne }, { 4, 1, Montagne },
        { -2, 0, Montagne }, { -2, 1, Montagne },

        { -7, -1, Eau }, { -7, 0, Eau }, { -7, 1, Eau },
        { 7, -1, Eau }, { 7, 0, Eau }, { 7, 1, Eau },
        { 0, -6, Eau }, { 1, -6, Eau }, { -1, -6, Eau }
    };

    int nb_biomes = (int)(sizeof(biomes) / sizeof(biomes[0]));
    for (int i = 0; i < nb_biomes; i++) {
        int bx = x + biomes[i].dx;
        int by = y + biomes[i].dy;
        if (bx >= 0 && bx < Largeur && by >= 0 && by < Hauteur) {
            map.TypeDeTerrain[by][bx] = biomes[i].terrain;
        }
    }

    map.Villes[y][x] = 1;
    map.Ressources[y][x] = 1;
    map.Unites[y][x] = 1;

    camera_center_on(x, y);


    timeout(50); // 50 ms

    while (1) {

        int ch = getch();

        if (ch == KEY_RESIZE) {
            endwin();
            refresh();
            erase();

            ComputeLayout();

            camera_set_viewport(
                MAP_WIDTH / HEX_COL_STEP + 2,
                MAP_HEIGHT / HEX_ROW_STEP + 2
            );
        }

        if (handle_input(ch, &x, &y))
            break;

        erase();

        DrawTopUi();
        draw_right_ui();
        DrawBottomUi();

        draw_map(map.TypeDeTerrain);
        draw_cursor(x, y);

        if (map.Villes[y][x] != 0) {
            mvprintw(0, 0, "Ville ID: %d", map.Villes[y][x]);
        }

        refresh();
    }

}