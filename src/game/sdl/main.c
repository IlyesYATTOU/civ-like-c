#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>
#include <stdlib.h>

#include "initSDL.h"
#include "camera.h"
#include "input.h"
#include "render_map.h"
#include "../game.h"
#include "../map.h"
#include "../cities.h"
#include "../unit.h"

int main(int argc, char* argv[])
{
    if (argc < 4) {
        printf("Usage: hauteur largeur seed\n");
        return -1;
    }

    int hauteur = atoi(argv[1]);
    int largeur = atoi(argv[2]);
    int seed = atoi(argv[3]);

    App app;
    if (!create_window("Civilization", &app)) {
        printf("Erreur init SDL\n");
        return -1;
    }

    Game game;
    Map map;

    game_init(&game);

    map.hauteur = 0;
    map.largeur = 0;
    if (!init_map_size(&map, hauteur, largeur)) {
        destroy_sdl(&app);
        printf("Erreur init map\n");
        return -1;
    }

    generate_map(&map, seed);

    int x = largeur / 2;
    int y = hauteur / 2;

    unit_create(COLON, x, y, &map, &game);

    city_create(&game, &map, y, x);
    map.cases[y][x].ville->population = 0;
    game.science_totale = 500;
    if (x + 10 < map.largeur) {
        unit_create(GUERRIER, x + 10, y, &map, &game);
    }
    if (x + 1 < map.largeur) {
        unit_create(GUERRIER, x + 1, y, &map, &game);
    }
    if (x - 1 >= 0) {
        unit_create(COLON, x - 1, y, &map, &game);
    }

    Camera cam;
    camera_init(&cam, 0, 0, 1.0f);

    Input input = {0};
    int selectedx = -1;
    int selectedy = -1;
    int running = 1;

    int w, h;
    while (running && app.running) {
        SDL_Event event;

        SDL_GetWindowSize(app.window, &w, &h);
        int taille_case = (int)(((float)w / (float)map.largeur) * cam.zoom);
        if (taille_case < 1) {
            taille_case = 1;
        }

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }

            inputs(&event, &input, &app, &cam, taille_case, map.largeur, map.hauteur, &selectedx, &selectedy);
        }

        SDL_RenderClear(app.renderer);
        render_map(&app, &map, &cam, selectedx, selectedy);
        SDL_RenderPresent(app.renderer);
    }

    destroy_sdl(&app);
    free_map_contents(&map);
    return 0;
}
