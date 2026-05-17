#include "../map.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <math.h>
#include "../map.h"
#include "../game.h"
#include "../cities.h"
#include "../unit.h"

typedef struct App {
    SDL_Window* window;
    SDL_Renderer *renderer;
    SDL_Texture *textures[8];
    int running;
} App;


int pgcd(int a, int b);
int create_window(char* title);
void destroy_sdl(int* textures,SDL_Renderer *renderer,SDL_Window *window);
