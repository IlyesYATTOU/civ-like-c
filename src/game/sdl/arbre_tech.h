#ifndef ARBRE_TECH_H
#define ARBRE_TECH_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "../technologies.h"
#include "../game.h"
#include "../client/render.h"


void SDL_DrawTechBox(SDL_Renderer* renderer, TTF_Font* font, TechNode* node, int x, int y, int selected, Game *game);
void SDL_DrawTechLink(SDL_Renderer* renderer, TechNode* parent, int camx, int camy, int w, int h);
void render_text(SDL_Renderer *renderer, TTF_Font *font, int x, int y, SDL_Color color, const char *text);
void SDL_DrawTechTree(SDL_Renderer* renderer, TTF_Font* font, int camx, int camy, Game *game, TechNode *selected, int w, int h);
void SDL_DrawTechInfoPanel(SDL_Renderer* renderer, TTF_Font* font, SDL_Texture *panel, Game *game, TechNode *selected,int w,int h, SDL_Rect *bouton_deploquer);
int TechIsRootNode(TechNode* node);

#endif