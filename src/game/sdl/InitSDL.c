#include "initSDL.h"
#include <SDL2/SDL_image.h>
#include <stdio.h>

int initSDL(App* app) {
    if (SDL_Init(SDL_INIT_EVERYTHING)!=0) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in init: %s", SDL_GetError());
        exit(-1);
    }
    atexit(SDL_Quit);

    if (IMG_Init(IMG_INIT_PNG) != IMG_INIT_PNG) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in image init: %s", IMG_GetError());
        exit(-1);
    }
    atexit(IMG_Quit);

    app->window = SDL_CreateWindow(
        "Civilization",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        1280,
        720,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
    );

    if (!app->window) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in window creation: %s", SDL_GetError());
        exit(-1);
    }

    app->renderer = SDL_CreateRenderer(
        app->window,
        -1,
        SDL_RENDERER_ACCELERATED
    );

    if (!app->renderer) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in renderer creation: %s", SDL_GetError());
        exit(-1);
    }

    app->terrain_textures[0] =
        IMG_LoadTexture(app->renderer, "static/plaine.png");

    app->terrain_textures[1] =
        IMG_LoadTexture(app->renderer, "static/foret.png");

    app->terrain_textures[2] =
        IMG_LoadTexture(app->renderer, "static/montagne.png");

    app->terrain_textures[3] =
        IMG_LoadTexture(app->renderer, "static/eau.png");

    app->terrain_textures[4] =
        IMG_LoadTexture(app->renderer, "static/desert.png");

    app->terrain_textures[5] =
        IMG_LoadTexture(app->renderer, "static/toundra.png");

    app->terrain_textures[6] =
        IMG_LoadTexture(app->renderer, "static/hexrouge.png");

    app->city_textures[0] =
        IMG_LoadTexture(app->renderer, "static/cities/Maison.png");

    app->city_textures[1] =
        IMG_LoadTexture(app->renderer, "static/cities/Maison2.png");

    app->city_textures[2] =
        IMG_LoadTexture(app->renderer, "static/cities/Maison3.png");

    app->city_textures[3] =
        IMG_LoadTexture(app->renderer, "static/cities/Maison4.png");

    app->running = 1;

    return 1;
}

void destroySDL(App* app)
{
    for (int i = 0; i < 7; i++) {
        SDL_DestroyTexture(app->terrain_textures[i]);
    }

    for (int i = 0; i < 4; i++) {
        SDL_DestroyTexture(app->city_textures[i]);
    }

    SDL_DestroyRenderer(app->renderer);
    SDL_DestroyWindow(app->window);

    IMG_Quit();
    SDL_Quit();
}