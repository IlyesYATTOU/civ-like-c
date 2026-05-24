#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "main_menu.h"
#include "initSDL.h"

void menu_init(Menu *menu, App *app) {
    menu->background = IMG_LoadTexture(app->renderer, "static/images/menu_background.png");
    menu->font = TTF_OpenFont("static/fonts/CitadelOfBlackrose.ttf", 32);

    menu->b_newgame = (SDL_Rect) {300,250,200,50};
    menu->b_load = (SDL_Rect) {300,320,200,50};
    menu->b_options = (SDL_Rect) {300,390,200,50};
    menu->b_quit = (SDL_Rect) {300,460,200,50};
}

void menu_render(Menu *menu, App *app) {
    SDL_RenderCopy(app->renderer, menu->background, NULL, NULL);
    render_bouton(app->renderer, menu->font, menu->b_newgame, "New game",app);
    render_bouton(app->renderer, menu->font, menu->b_load, "Load", app);
    render_bouton(app->renderer, menu->font, menu->b_options, "Options", app);
    render_bouton(app->renderer, menu->font, menu->b_quit, "Quit", app);
}

int pointbutton(int x, int y, SDL_Rect rect) {
    if (x>= rect.x && x<= rect.x + rect.w) {
        if (y>= rect.y && y<= rect.y + rect.h) {
            return 1;
        }
    }
    return 0;
}

void render_bouton(SDL_Renderer *renderer, TTF_Font *font, SDL_Rect buton, const char *text, App *app) {
    SDL_SetRenderDrawColor(renderer, 50, 50, 80, 255);
    SDL_RenderFillRect(renderer, &buton);

    SDL_Color blanc = {255,255,255,255};
    TTF_Font *title = TTF_OpenFont("static/fonts/CitadelOfBlackrose.ttf", 100);
    SDL_Surface *surface = TTF_RenderText_Solid(title, "Civilization", blanc);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    int titlew, titleh;
    SDL_QueryTexture(texture, NULL,NULL, &titlew, &titleh);
    int sw,sh;
    SDL_GetWindowSize(app->window, &sw, &sh);
    SDL_Rect dest = {(sw-titlew)/2,50,titlew,titleh};
    SDL_RenderCopy(renderer, texture, NULL, &dest);
    SDL_DestroyTexture(texture);


    SDL_Surface *surface2 = TTF_RenderText_Solid(font, text, blanc);
    SDL_Texture *texture2 = SDL_CreateTextureFromSurface(renderer, surface2);
    int w,h;
    SDL_QueryTexture(texture2, NULL,NULL, &w,&h);
    SDL_Rect dest2 = {buton.x+ (buton.w-w)/2, buton.y+(buton.h-h)/2, w, h};
    SDL_RenderCopy(renderer, texture2, NULL, &dest2);
    SDL_FreeSurface(surface2);
    SDL_DestroyTexture(texture2);
}