#ifndef INITSDL_H
#define INITSDL_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

typedef struct App {
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* textures[8];
    SDL_Texture* house_textures[4];
    SDL_Texture* unit_textures[2];
    SDL_Texture* camp[1];
    int running;
} App;

int pgcd(int a, int b);
int create_window(char* title, App* app);
void destroy_sdl(App* app);

#endif
