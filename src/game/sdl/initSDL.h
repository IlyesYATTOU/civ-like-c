#ifndef APP_H
#define APP_H

#include <SDL2/SDL.h>
#include "../game.h"
#include "../map.h"

typedef struct {

    SDL_Window* window;
    SDL_Renderer* renderer;

    SDL_Texture* terrain_textures[7];
    SDL_Texture* city_textures[4];

    int running;

    int window_w;
    int window_h;

} App;

int initSDL(App* app);

void destroySDL(App* app);

#endif