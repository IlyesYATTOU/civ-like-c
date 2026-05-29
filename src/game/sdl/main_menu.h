#ifndef MAIN_MenuDem_H
#define MAIN_MenuDem_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "initSDL.h"

typedef struct {
    SDL_Texture* background;
    SDL_Texture* title;
    SDL_Rect b_newgame;
    SDL_Rect b_load;
    SDL_Rect b_quit;
    TTF_Font* font;
    TTF_Font* font_title;
} MenuDem;

typedef struct {
    SDL_Texture* title;
    SDL_Rect b_resume;
    SDL_Rect b_save;
    SDL_Rect b_options;
    SDL_Rect b_quit;
    TTF_Font* font;
} MenuPause;

typedef struct {
    TTF_Font *font;
    TTF_Font *font_title;
    SDL_Rect b_menu;
    int score;
    int condition;
} MenuFin;

void MenuDem_init(MenuDem *MenuDem, App *app);
void InitMenuPause(MenuPause *MenuPause, App *app);
void MenuDem_render(MenuDem *MenuDem, App *app);
void RenderMenuPause(MenuPause *MenuPause, App *app);
void MenuFin_init(MenuFin *mf, App*app);
void MenuFin_render(MenuFin *mf, App *app);
int pointbutton(int x, int y, SDL_Rect rect);
void render_bouton(SDL_Renderer *renderer, TTF_Font *font, SDL_Rect buton, const char *text);

#endif
