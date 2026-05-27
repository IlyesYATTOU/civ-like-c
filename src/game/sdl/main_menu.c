#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "main_MenuDem.h"
#include "initSDL.h"

void MenuDem_init(MenuDem *MenuDem, App *app) {
    MenuDem->background = IMG_LoadTexture(app->renderer, "static/images/MenuDem_background.png");
    MenuDem->font = TTF_OpenFont("static/fonts/CitadelOfBlackrose.ttf", 32);
    int w,h;
    SDL_GetWindowSize(app->window, &w,&h);

    float scalex = w/800;
    float scaley = h/600;

    int bx = (int) (300*scalex);
    int bw= (int) (200*scalex);
    int bh = (int)(50*scaley);
    int by = (int)(200*scaley);
    int bspacing = bh+10;
    
    MenuDem->b_newgame = (SDL_Rect) {bx,by,bw,bh};
    MenuDem->b_load = (SDL_Rect) {bx,by+bspacing,bw,bh};
    MenuDem->b_options = (SDL_Rect) {bx,by+2*bspacing,bw,bh};
    MenuDem->b_quit = (SDL_Rect) {bx,by+3*bspacing,bw,bh};
}

void InitMenuPause(MenuPause *MenuPause, App *app) {

 MenuPause->background = IMG_LoadTexture(app->renderer, "static/images/MenuPause_background.png");
    MenuPause->font = TTF_OpenFont("static/fonts/CitadelOfBlackrose.ttf", 32);
    int w,h;
    SDL_GetWindowSize(app->window, &w,&h);

    float scalex = w/2;
    float scaley = h/2;

    int bx = (int)(scalex);
    int bw= (int)(scalex);
    int bh = (int)(scaley);
    int by = (int)(scaley);
    int bspacing = bh+10;
    
    MenuPause->b_resume = (SDL_Rect) {bx,by,bw,bh};
    MenuPause->b_save = (SDL_Rect) {bx,by+bspacing,bw,bh};
    MenuPause->b_options = (SDL_Rect) {bx,by+2*bspacing,bw,bh};
    MenuPause->b_quit = (SDL_Rect) {bx,by+3*bspacing,bw,bh};
}

void MenuDem_render(MenuDem *MenuDem, App *app) {
    int w,h;
    SDL_GetWindowSize(app->window, &w,&h);
    int iw, ih;
    SDL_QueryTexture(MenuDem->background,NULL,NULL,&iw,&ih);
    float ratio = (float)iw/(float)ih;
    int neww =w;
    int newh =(int)(w/ratio);

    if(newh<h) {
        newh=h;
        neww= (int)(h*ratio);
    }

    SDL_Rect bg_rect = { (w-neww)/2, (h-newh)/2, neww, newh};
    SDL_RenderCopy(app->renderer, MenuDem->background, NULL, &bg_rect);
    render_bouton(app->renderer, MenuDem->font, MenuDem->b_newgame, "New game");
    render_bouton(app->renderer, MenuDem->font, MenuDem->b_load, "Load");
    render_bouton(app->renderer, MenuDem->font, MenuDem->b_options, "Options");
    render_bouton(app->renderer, MenuDem->font, MenuDem->b_quit, "Quit");


    int fontsizet = h/8;
    SDL_Color blanc = {255,255,255,255};
    TTF_Font *title = TTF_OpenFont("static/fonts/CitadelOfBlackrose.ttf", fontsizet);
    SDL_Surface *surface = TTF_RenderText_Solid(title, "Civilization", blanc);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(app->renderer, surface);
    SDL_FreeSurface(surface);
    int titlew, titleh;
    SDL_QueryTexture(texture, NULL,NULL, &titlew, &titleh);
    int sw,sh;
    SDL_GetWindowSize(app->window, &sw, &sh);
    SDL_Rect dest = {MenuDem->b_newgame.x-90, MenuDem->b_newgame.y-titleh-20,titlew,titleh};
    SDL_RenderCopy(app->renderer, texture, NULL, &dest);
    SDL_DestroyTexture(texture);
    TTF_CloseFont(title);
}

void RenderMenuPause(MenuPause *MenuPause, App *app) {

}

int pointbutton(int x, int y, SDL_Rect rect) {
    if (x>= rect.x && x<= rect.x + rect.w) {
        if (y>= rect.y && y<= rect.y + rect.h) {
            return 1;
        }
    }
    return 0;
}

void render_bouton(SDL_Renderer *renderer, TTF_Font *font, SDL_Rect buton, const char *text) {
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

