#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "main_menu.h"
#include "initSDL.h"

void MenuDem_init(MenuDem *MenuDem, App *app) {
    MenuDem->background = IMG_LoadTexture(app->renderer, "static/images/menu_background.png");
    MenuDem->font = TTF_OpenFont("static/fonts/CitadelOfBlackrose.ttf", 32);
    int w,h;
    SDL_GetWindowSize(app->window, &w,&h);
    int fontsizet =h/8;
    MenuDem->font_title= TTF_OpenFont("static/fonts/CitadelOfBlackrose.ttf",fontsizet);
    float scalex = w/800;
    float scaley = h/600;

    int bx = (int) (300*scalex);
    int bw= (int) (200*scalex);
    int bh = (int)(50*scaley);
    int by = (int)(200*scaley);
    int bspacing = bh+10;
    
    MenuDem->b_newgame = (SDL_Rect) {bx,by+bspacing,bw,bh};
    MenuDem->b_load = (SDL_Rect) {bx,by+2*bspacing,bw,bh};
    MenuDem->b_quit = (SDL_Rect) {bx,by+3*bspacing,bw,bh};
}

void InitMenuPause(MenuPause *mp, App *app) {
    mp->font = TTF_OpenFont("static/fonts/CitadelOfBlackrose.ttf", 32);
    int w,h;
    SDL_GetWindowSize(app->window, &w,&h);

    int bw =250;
    int bh=55;
    int bx = (w-bw)/2;
    int bspacing = bh+15;
    int by = h/2-bspacing;
    
    mp->b_resume = (SDL_Rect) {bx,by,bw,bh};
    mp->b_save = (SDL_Rect) {bx,by+bspacing,bw,bh};
    mp->b_quit = (SDL_Rect) {bx,by+2*bspacing,bw,bh};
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
    render_bouton(app->renderer, MenuDem->font, MenuDem->b_quit, "Quit");

    FILE *file =fopen("savegame.sav", "r");
    if (file ==NULL) {
        SDL_SetRenderDrawColor(app->renderer,100,100,100,255);
        SDL_RenderFillRect(app->renderer, &MenuDem->b_load);
        SDL_Color gris = {180,180,180,255};
        SDL_Surface *surface = TTF_RenderText_Solid(MenuDem->font, "Load",gris);
        SDL_Texture *texture = SDL_CreateTextureFromSurface(app->renderer,surface);
        int tw,th;
        SDL_QueryTexture(texture, NULL,NULL, &tw,&th);
        SDL_Rect dest = {MenuDem->b_load.x+(MenuDem->b_load.w-tw)/2,MenuDem->b_load.y+(MenuDem->b_load.h-th)/2, tw,th};
        SDL_RenderCopy(app->renderer,texture,NULL,&dest);
        SDL_FreeSurface(surface);
        SDL_DestroyTexture(texture);
    }
    else {
        fclose(file);
        render_bouton(app->renderer, MenuDem->font, MenuDem->b_load, "Load");
    }


    SDL_Color blanc = {255,255,255,255};
    SDL_Surface *surface = TTF_RenderText_Solid(MenuDem->font_title, "Civilization", blanc);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(app->renderer, surface);
    SDL_FreeSurface(surface);
    int titlew, titleh;
    SDL_QueryTexture(texture, NULL,NULL, &titlew, &titleh);
    int sw,sh;
    SDL_GetWindowSize(app->window, &sw, &sh);
    SDL_Rect dest = {MenuDem->b_newgame.x-90, MenuDem->b_newgame.y-titleh-20,titlew,titleh};
    SDL_RenderCopy(app->renderer, texture, NULL, &dest);
    SDL_DestroyTexture(texture);
}

void RenderMenuPause(MenuPause *mp, App *app) {
    int w,h;
    SDL_GetWindowSize(app->window,&w,&h);

    int bw =250;
    int bh=55;
    int bx = (w-bw)/2;
    int bspacing = bh+15;
    int by = (h/2)-bspacing;

    mp->b_resume = (SDL_Rect) {bx,by,bw,bh};
    mp->b_save = (SDL_Rect) {bx,by+bspacing,bw,bh};
    mp->b_quit = (SDL_Rect) {bx,by+2*bspacing,bw,bh};

    SDL_SetRenderDrawBlendMode(app->renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(app->renderer,0,0,0,150);
    SDL_Rect overlay = {0,0,w,h};
    SDL_RenderFillRect(app->renderer, &overlay);

    SDL_SetRenderDrawColor(app->renderer,30,30,50,230);
    SDL_Rect panel = {bx-20, by-20, bw+40, 3*bspacing+20};
    SDL_RenderFillRect(app->renderer,&panel);

    render_bouton(app->renderer, mp->font, mp->b_resume, "Reprendre");
    render_bouton(app->renderer, mp->font, mp->b_save, "Sauvegarder");
    render_bouton(app->renderer, mp->font, mp->b_quit, "Quitter");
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


void MenuFin_init(MenuFin* mf, App* app) {
    int w, h;
    SDL_GetWindowSize(app->window, &w, &h);
    mf->font       = TTF_OpenFont("static/fonts/CitadelOfBlackrose.ttf", 32);
    mf->font_title = TTF_OpenFont("static/fonts/CitadelOfBlackrose.ttf", h / 8);
    int bw = 250, bh = 55;
    mf->b_menu = (SDL_Rect){(w - bw) / 2, h * 2 / 3, bw, bh};
    mf->score = 0;
    mf->condition = 0;
}

void MenuFin_render(MenuFin* mf, App* app) {
    int w, h;
    SDL_GetWindowSize(app->window, &w, &h);

    SDL_SetRenderDrawBlendMode(app->renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(app->renderer, 0, 0, 0, 200);
    SDL_Rect overlay = {0, 0, w, h};
    SDL_RenderFillRect(app->renderer, &overlay);

    const char* titre = (mf->condition == 1) ? "Victoire !" : "Defaite";
    SDL_Color couleur = (mf->condition == 1)
        ? (SDL_Color){255, 215, 0, 255}
        : (SDL_Color){220, 50, 50, 255};

    SDL_Surface* s = TTF_RenderText_Solid(mf->font_title, titre, couleur);
    SDL_Texture* t = SDL_CreateTextureFromSurface(app->renderer, s);
    int tw, th;
    SDL_QueryTexture(t, NULL, NULL, &tw, &th);
    SDL_Rect dest_titre = {(w - tw) / 2, h / 6, tw, th};
    SDL_RenderCopy(app->renderer, t, NULL, &dest_titre);
    SDL_FreeSurface(s);
    SDL_DestroyTexture(t);

    char score_text[64];
    snprintf(score_text, sizeof(score_text), "Score : %d", mf->score);
    SDL_Surface* ss = TTF_RenderText_Solid(mf->font, score_text, (SDL_Color){255, 255, 255, 255});
    SDL_Texture* ts = SDL_CreateTextureFromSurface(app->renderer, ss);
    int sw, sh;
    SDL_QueryTexture(ts, NULL, NULL, &sw, &sh);
    SDL_Rect dest_score = {(w - sw) / 2, h / 2, sw, sh};
    SDL_RenderCopy(app->renderer, ts, NULL, &dest_score);
    SDL_FreeSurface(ss);
    SDL_DestroyTexture(ts);

    mf->b_menu = (SDL_Rect){(w - 250) / 2, h * 2 / 3, 250, 55};
    render_bouton(app->renderer, mf->font, mf->b_menu, "Retour au menu");
}