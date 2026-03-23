#include <ncurses.h>
#include "game/map.h"
#include "game/client/render.h"
#include "game/client/input.h"
#include "game/client/ncurses_init.h"
#include "game/client/camera.h"

int main() {
    init_ncurses();
    ComputeLayout();

    camera_set_viewport((MAP_WIDTH / HEX_COL_STEP), (MAP_HEIGHT / HEX_ROW_STEP));

    Map map;
    generate_map(&map);
    map.TypeDeTerrain[Hauteur / 2][Largeur / 2] = Montagne; // Juste pour tester le rendu
    map.TypeDeTerrain[Hauteur / 2][Largeur / 2 + 1] = Foret; // Juste pour tester le rendu
    map.TypeDeTerrain[Hauteur / 2][Largeur / 2 - 1] = Desert; // Juste pour tester le rendu
    map.TypeDeTerrain[Hauteur / 2 + 1][Largeur / 2] = Eau; // Juste pour tester le rendu
    map.TypeDeTerrain[Hauteur / 2 - 1][Largeur / 2] = Toundra; // Juste pour tester le rendu
    map.TypeDeTerrain[Hauteur / 2 + 1][Largeur / 2 + 1] = Plaine; // Juste pour tester le rendu
    map.Villes[Hauteur / 2][Largeur / 2] = 1; // Juste pour tester l'affichage de l'ID de la ville
    map.Ressources[Hauteur / 2][Largeur / 2] = 1; // Juste pour tester l'affichage de la ressource
    map.Unites[Hauteur / 2][Largeur / 2] = 1; // Juste pour tester l'affichage de l'unité

    int x = Largeur / 2;
    int y = Hauteur / 2;

    camera_center_on(x, y);



    while (1) {
        clear();
        draw_map(map.TypeDeTerrain);
        draw_right_ui();
        DrawTopUi();
        DrawBottomUi();
        draw_cursor(x, y);
        if (map.Villes[y][x] != 0) {
            mvprintw(0, 0, "Ville ID: %d", map.Villes[y][x]);
        }

        refresh();

        int ch = getch();
        if (handle_input(ch, &x, &y))
            break;
    }

    end_ncurses();
    return 0;
}