#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdio.h>

#include "initSDL.h"
#include "camera.h"
#include "input.h"
#include "RenderMap.h"
#include "../game.h"
#include "../map.h"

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

    if (!initSDL(&app)) {
        printf("Erreur init SDL\n");
        return -1;
    }

    Game game;
    Map map;

    game_init(&game);
    generate_map(&map, seed);


    Camera camera;
    camera_init(&camera);

    InputState input = {0};

    int selectedx = -1;
    int selectedy = -1;

    int running = 1;


    while (running) {

        SDL_Event event;

        SDL_GetWindowSize(
            app.window,
            &app.window_w,
            &app.window_h
        );

        while (SDL_PollEvent(&event)) {

            handle_input(&event, &input, &game, &map,&camera,&selectedx, &selectedy, largeur,hauteur,64);


            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }

        SDL_RenderClear(app.renderer);
        render_map(&app,&map,&camera,selectedx, selectedy,largeur,hauteur,64);
        SDL_RenderPresent(app.renderer);
    }

    destroySDL(&app);

    return 0;
}