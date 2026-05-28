#ifndef INTERFACE_MAP_H
#define INTERFACE_MAP_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "initSDL.h"

typedef struct {
    SDL_Texture* title;
    SDL_Rect b_tour;
    SDL_Rect b_arbretech;
    TTF_Font* font;
} Interface;

void interface_init(Interface *interface, App *app);
void interface_render(Interface *interface, App *app);
void render_bouton_interface(SDL_Renderer *renderer, TTF_Font *font, SDL_Rect buton, const char *text);

#endif
