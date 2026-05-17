#ifndef INITSDL_H
#define INITSDL_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

typedef struct App {
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* textures[8];
    int window_w;
    int window_h;
    int running;
} App;

int pgcd(int a, int b);
int create_window(char* title, App* app);
void destroy_sdl(App* app);

#endif
