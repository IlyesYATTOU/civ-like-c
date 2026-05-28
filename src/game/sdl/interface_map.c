#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "interface_map.h"
#include "initSDL.h"

void interface_init(Interface *interface, App *app) {
    interface->font = TTF_OpenFont("static/fonts/AppleGaramond.ttf", 32);

    int w,h;
    SDL_GetWindowSize(app->window, &w,&h);

    int bw = 150;
    int bh= 50;
    int bspacing = bw+10;
    interface->b_tour = (SDL_Rect) {w-bw-20,h-bh-20,bw,bh};
    interface->b_arbretech = (SDL_Rect) {w-bw-20-bspacing, h-bh-20,bw,bh};
}

void interface_render(Interface *interface, App *app) {
    int w,h;
    SDL_GetWindowSize(app->window, &w,&h);
    int bw = 150;
    int bh= 50;
    int bspacing = bw+10;
    
    interface->b_tour = (SDL_Rect) {w-bw-20,h-bh-20,bw,bh};
    interface->b_arbretech = (SDL_Rect) {w-bw-20-bspacing, h-bh-20,bw,bh};
    render_bouton_interface(app->renderer, interface->font, interface->b_tour, "Fin tour");
    render_bouton_interface(app->renderer, interface->font, interface->b_arbretech, "Arbre");
}

void render_bouton_interface(SDL_Renderer *renderer, TTF_Font *font, SDL_Rect buton, const char *text) {
    SDL_SetRenderDrawColor(renderer, 50, 50, 80, 255);
    SDL_RenderFillRect(renderer, &buton);

    SDL_Color blanc = {255,255,255,255};

    SDL_Surface *surface= TTF_RenderText_Solid(font, text, blanc);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    
    int w,h;
    SDL_QueryTexture(texture, NULL,NULL, &w,&h);
    SDL_Rect dest = {buton.x+ (buton.w-w)/2, buton.y+(buton.h-h)/2, w, h};
    SDL_RenderCopy(renderer, texture, NULL, &dest);
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}