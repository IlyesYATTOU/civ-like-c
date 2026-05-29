#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "interface_map.h"
#include "initSDL.h"
#include "../game.h"
#include "arbre_tech.h"

void interface_init(Interface *interface, App *app) {
    interface->font = TTF_OpenFont("static/fonts/AppleGaramond.ttf", 32);
    interface->banner_top = IMG_LoadTexture(app->renderer, "static/ui/banner_top.png");
    interface->icon_or = IMG_LoadTexture(app->renderer, "static/ui/icon_or.png");
    interface->icon_science= IMG_LoadTexture(app->renderer, "static/ui/icon_science.png");
    interface->tech_bg= IMG_LoadTexture(app->renderer, "static/ui/sprite_arbre.png");
    interface->arbre_visible=0;


    int w,h;
    SDL_GetWindowSize(app->window, &w,&h);

    int bw = 150;
    int bh= 50;
    int bspacing = bw+10;
    interface->b_tour = (SDL_Rect) {w-bw-20,h-bh-20,bw,bh};
    interface->b_arbretech = (SDL_Rect) {w-bw-20-bspacing, h-bh-20,bw,bh};
}

void interface_render(Interface *interface, App *app, Game* game) {
    int w,h;
    SDL_GetWindowSize(app->window, &w,&h);
    int bw = 150;
    int bh= 50;
    int bspacing = bw+10;
    
    interface->b_tour = (SDL_Rect) {w-bw-20,h-bh-20,bw,bh};
    interface->b_arbretech = (SDL_Rect) {w-bw-20-bspacing, h-bh-20,bw,bh};
    render_bouton_interface(app->renderer, interface->font, interface->b_tour, "Fin tour");
    render_bouton_interface(app->renderer, interface->font, interface->b_arbretech, "Arbre");

    int rw = w;
    int rh = 500;
    SDL_Rect bannert = { 0,2, rw, rh};
    SDL_RenderCopy(app->renderer, interface->banner_top, NULL, &bannert);
    
    char tour[32];
    char or[32];
    char science[32];

    snprintf(tour, sizeof(tour), "Tour : %d", game->tour);
    render_texte_centre(app,app->renderer, interface->font, bannert, tour);
    snprintf(or, sizeof(or), "%d", game->or_total);
    snprintf(science, sizeof(science), "%d", game->science_totale);
    render_texte_droite_gauche(app,interface, bannert, or, science);

    if (interface->arbre_visible) {
        int w2,h2;
        SDL_GetWindowSize(app->window, &w2,&h2);

        SDL_SetRenderDrawBlendMode(app->renderer,SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(app->renderer, 0,0,0,180);
        SDL_Rect overlay = {35,40,w*0.94,h*0.94};
        SDL_RenderFillRect(app->renderer,&overlay);
        SDL_SetRenderDrawBlendMode(app->renderer, SDL_BLENDMODE_NONE);
        SDL_DrawTechTree(app->renderer, interface->font, interface->camx, interface->camy,game,interface->selected,w2,h2);
        SDL_DrawTechInfoPanel(app->renderer, interface->font, interface->tech_bg,game,interface->selected,w2,h2, &interface->bouton_debloquer);
        return;
    }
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

void render_texte_centre(App *app, SDL_Renderer* renderer, TTF_Font* font, SDL_Rect banner, const char *text) {
    SDL_Color blanc = {255,255,255,255};

    SDL_Surface *surface= TTF_RenderText_Solid(font, text, blanc);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);

    int tw,th;
    SDL_QueryTexture(texture,NULL,NULL,&tw,&th);
    SDL_Rect text_rect1 = { banner.x+(banner.w-tw)/2, banner.y+(60-th)/2, tw, th};

    SDL_RenderCopy(app->renderer,texture, NULL, &text_rect1);
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

void render_texte_droite_gauche(App *app, Interface* interface, SDL_Rect banner, const char *text1, const char *text2) {
    TTF_Font* font = interface->font;
    SDL_Renderer* renderer = app->renderer;

    SDL_Color blanc = {255,255,255,255};

    SDL_Surface *surface1 = TTF_RenderText_Solid(font, text1, blanc);
    SDL_Texture *texture1 = SDL_CreateTextureFromSurface(renderer, surface1);

    SDL_Surface *surface2 = TTF_RenderText_Solid(font, text2, blanc);
    SDL_Texture *texture2 = SDL_CreateTextureFromSurface(renderer, surface2);

    int tw1,th1,tw2,th2;
    int icon_size = 40;

    SDL_QueryTexture(texture1,NULL,NULL,&tw1,&th1);
    SDL_QueryTexture(texture2,NULL,NULL,&tw2,&th2);

    int marge =150;
    
    SDL_Rect text_rect1 = { banner.x+banner.w-marge-tw1, banner.y+(60-th1)/2, tw1, th1};
    SDL_Rect text_rect2 = { banner.x+marge+icon_size, banner.y+(60-th2)/2, tw2, th2};

    SDL_Rect icon_or_rect = {text_rect1.x-icon_size-5, banner.y+(60-icon_size)/2, icon_size, icon_size};
    SDL_Rect icon_science_rect = {text_rect2.x-icon_size-5, banner.y+(60-icon_size)/2, icon_size, icon_size};

    SDL_RenderCopy(app->renderer,texture1, NULL, &text_rect1);
    SDL_RenderCopy(app->renderer, texture2, NULL, &text_rect2);
    SDL_RenderCopy(app->renderer, interface->icon_science, NULL, &icon_science_rect);
    SDL_RenderCopy(app->renderer, interface->icon_or, NULL, &icon_or_rect);
    SDL_FreeSurface(surface1);
    SDL_DestroyTexture(texture1);
    SDL_FreeSurface(surface2);
    SDL_DestroyTexture(texture2);
}
