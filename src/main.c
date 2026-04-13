#include <ncurses.h>
#include <locale.h>

#include "game/map.h"
#include "game/client/render.h"
#include "game/client/input.h"
#include "game/client/ncurses_init.h"
#include "game/client/render/camera.h"
#include "game/technologies.h"
#include "game/game.h"


typedef struct {
    int dx;
    int dy;
    Terrain terrain;
} BiomePlacement;

void render_frame(Map *map, int x, int y, Tech* root, Game* game) {
    (void)root;
    erase(); // Efface stdscr
    wnoutrefresh(stdscr); // stdscr (fond de terminal noir classique) en PREMIER

    DrawBackground(); // Efface map_win

    DrawMap(map->TypeDeTerrain);

    bool has_above_hex = (y >= 2);
    Terrain t_above = has_above_hex ? map->TypeDeTerrain[y - 2][x] : Plaine;

    draw_cursor(x, y, map->TypeDeTerrain[y][x], t_above, has_above_hex);

    wnoutrefresh(map_win); // Prépare l'affichage de map_win par dessus


    // DrawTechTree(root);
    DrawTopUi(game);
    DrawRightUi();
    DrawBottomUi();
    DrawUnitUI(x, y);

    doupdate(); // Applique le tout en une seule fois
}

int main() {
    Game game;
    game_init(&game);
    setlocale(LC_ALL, "");

    init_ncurses();
    ComputeLayout();
    InitUI();
    Tech* root = init_tech_tree();

    Map map;
    generate_map(&map, 32);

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

        if (handle_input(ch, &x, &y)) {
            //render_frame(&map, x, y, root);
            break;
        }

        render_frame(&map, x, y, root, &game);
    }

    end_ncurses();
    return 0;
}