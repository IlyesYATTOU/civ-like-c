#ifndef MAIN_MENU_H
#define MAIN_MENU_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "initSDL.h"

typedef struct {
    SDL_Texture* background;
    SDL_Texture* title;
    SDL_Rect b_newgame;
    SDL_Rect b_load;
    SDL_Rect b_options;
    SDL_Rect b_quit;
    TTF_Font* font;
} Menu;

void menu_init(Menu *menu, App *app);
void menu_render(Menu *menu, App *app);
int pointbutton(int x, int y, SDL_Rect rect);
void render_bouton(SDL_Renderer *renderer, TTF_Font *font, SDL_Rect buton, const char *text);

#endif
