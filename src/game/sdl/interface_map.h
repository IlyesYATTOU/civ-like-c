#ifndef INTERFACE_MAP_H
#define INTERFACE_MAP_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "initSDL.h"
#include "../game.h"
#include "arbre_tech.h"

typedef struct {
    SDL_Texture* title;
    SDL_Texture* banner_top;
    SDL_Texture* icon_or;
    SDL_Texture* icon_science;
    SDL_Texture* tech_bg;
    SDL_Rect b_tour;
    SDL_Rect b_arbretech;
    TTF_Font* font;
    int arbre_visible;
    int camx;
    int camy;
    TechNode* selected;
    SDL_Rect bouton_debloquer;
} Interface;

void interface_init(Interface *interface, App *app);
void interface_render(Interface *interface, App *app, Game *game);
void render_bouton_interface(SDL_Renderer *renderer, TTF_Font *font, SDL_Rect buton, const char *text);
void render_texte_centre(App *app, SDL_Renderer* renderer, TTF_Font* font, SDL_Rect banner, const char *text);
void render_texte_droite_gauche(App *app, Interface* interface, SDL_Rect banner, const char *text1, const char *text2);

#endif
