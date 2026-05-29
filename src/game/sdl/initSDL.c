#include <stdlib.h>
#include <stdio.h>

#include "initSDL.h"


int pgcd(int a, int b) {
    while (b!=0) {
        int c=b;
        b=a%b;
        a=c;
    }
    return a;
}

int create_window(char* title, App* app) {
    if (app == NULL) {
        return 0;
    }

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

    if (TTF_Init() ==-1) {
        fprintf(stderr, "Error in ttf : %s", TTF_GetError());
        exit(-1);
    }
    atexit(TTF_Quit);

    app->window = SDL_CreateWindow(title, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 800, 600, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!app->window) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in window init: %s", SDL_GetError());
        exit(-1);
    }

    app->renderer = SDL_CreateRenderer(app->window, -1, SDL_RENDERER_ACCELERATED);
    if (!app->renderer) {
        app->renderer = SDL_CreateRenderer(app->window, -1, SDL_RENDERER_SOFTWARE);
    }
    if (!app->renderer) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in renderer init: %s", SDL_GetError());
        exit(-1);
    }
    
    app->textures[0] = IMG_LoadTexture(app->renderer, "static/tiles/plaine.png");
    app->textures[1] = IMG_LoadTexture(app->renderer, "static/tiles/foret.png");
    app->textures[2] = IMG_LoadTexture(app->renderer, "static/tiles/montagne.png");
    app->textures[3] = IMG_LoadTexture(app->renderer, "static/tiles/eau.png");
    app->textures[4] = IMG_LoadTexture(app->renderer, "static/tiles/desert.png");
    app->textures[5] = IMG_LoadTexture(app->renderer, "static/tiles/toundra.png");
    app->textures[6] = IMG_LoadTexture(app->renderer, "static/tiles/hexrouge.png");
    app->textures[7] = IMG_LoadTexture(app->renderer, "static/cities/buildings/single_house_yellow.png");
    
    
    app->house_textures[0] = IMG_LoadTexture(app->renderer, "static/cities/Buildings/MAISON/Maison.png");
    app->house_textures[1] = IMG_LoadTexture(app->renderer, "static/cities/Buildings/MAISON/maison2.png");
    app->house_textures[2] = IMG_LoadTexture(app->renderer, "static/cities/Buildings/MAISON/maison3.png");
    app->house_textures[3] = IMG_LoadTexture(app->renderer, "static/cities/Buildings/MAISON/maison4.png");


    app->unit_textures[0] = IMG_LoadTexture(app->renderer, "static/units/Guerrier.png");
    app->unit_textures[1] = IMG_LoadTexture(app->renderer, "static/units/GuerrierBarbare.png");

    app->camp[0] = IMG_LoadTexture(app->renderer, "static/cities/barbares/barbare_camp.png");

    app->running = 1;
    return 1;
}

void destroy_sdl(App* app) {
    if (app == NULL) {
        return;
    }

    for (int i=0;i<8;i++) {
        SDL_DestroyTexture(app->textures[i]);
    }
    for (int i=0;i<4;i++) {
        SDL_DestroyTexture(app->house_textures[i]);
    }
    SDL_DestroyRenderer(app->renderer);
    SDL_DestroyWindow(app->window);
}