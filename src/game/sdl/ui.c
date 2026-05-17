#include "ui.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <string.h>

static TTF_Font* menu_font = NULL;
static SDL_Texture* parchment_tex = NULL;

int Citymenu_Init(Citymenu* cm, App* app) {
    if (!cm) return 0;
    cm->visible = 0;
    cm->selected_city = NULL;
    cm->selection = 0;
    cm->list_selection = 0;
    cm->focus = 0;

    if (menu_font == NULL) {
        menu_font = TTF_OpenFont("static/fonts/AppleGaramond.ttf", 16);
        if (!menu_font) {
            fprintf(stderr, "Failed to open font: %s\n", TTF_GetError());
            return 0;
        }
    }
    if (parchment_tex == NULL && app != NULL && app->renderer != NULL) {
        parchment_tex = IMG_LoadTexture(app->renderer, "static/Ui/ParcheminLong.png");
        if (!parchment_tex) {
            fprintf(stderr, "Warning: failed to load parchment texture: %s\n", IMG_GetError());
            // not fatal
        }
    }
    return 1;
}

void Citymenu_Destroy(Citymenu* cm) {
    (void)cm;
    if (menu_font) {
        TTF_CloseFont(menu_font);
        menu_font = NULL;
    }
    if (parchment_tex) {
        SDL_DestroyTexture(parchment_tex);
        parchment_tex = NULL;
    }
}

int Citymenu_HandleEvent(SDL_Event* event, Citymenu* cm, Map* map, Game* game) {
    if (!cm || !cm->visible) return 0;
    (void)map;
    (void)game;
    if (event->type == SDL_KEYDOWN) {
        switch (event->key.keysym.sym) {
            case SDLK_UP:
                if (cm->focus == 0) {
                    cm->list_selection--;
                    if (cm->list_selection < 0) cm->list_selection = 2; // wrap
                } else {
                    cm->selection--;
                    if (cm->selection < 0) cm->selection = 1;
                }
                return 1;
            case SDLK_DOWN:
                if (cm->focus == 0) {
                    cm->list_selection++;
                    if (cm->list_selection > 2) cm->list_selection = 0;
                } else {
                    cm->selection++;
                    if (cm->selection > 1) cm->selection = 0;
                }
                return 1;
            case SDLK_LEFT:
            case SDLK_RIGHT:
                // no-op in simple mode
                return 1;
            case SDLK_ESCAPE:
                cm->visible = 0;
                cm->selected_city = NULL;
                return 1;
                case SDLK_RETURN:
            case SDLK_KP_ENTER:
                // Actions basiques: 0 => produire une unité, 1 => construire un batiment
                    if (cm->selection == 0) {
                    // Placeholder: marquer la ville pour création d'unité
                    // TODO: ouvrir le menu de création d'unité SDL
                    printf("SDL: Demande produire unité pour la ville id=%d\n", cm->selected_city ? cm->selected_city->id : -1);
                } else {
                    printf("SDL: Demande construire batiment pour la ville id=%d\n", cm->selected_city ? cm->selected_city->id : -1);
                }
                cm->visible = 0;
                cm->selected_city = NULL;
                return 1;
        }
    }

        if (event->type == SDL_MOUSEBUTTONDOWN) {
            cm->visible = 0;
            cm->selected_city = NULL;
            return 1;
        }
    return 0;
}

void Citymenu_Render(App* app, Map* map, Camera* cam, Citymenu* cm) {
    if (!cm || !cm->visible || !cm->selected_city) return;

    SDL_Renderer* renderer = app->renderer;
    int w, h;
    SDL_GetWindowSize(app->window, &w, &h);

   
    (void)cam;
    (void)map;
   
    int parch_w = 320;
    int parch_h = h - 80;
    int parch_x = 16;
    int parch_y = 40;

    SDL_Rect parchRect = { parch_x, parch_y, parch_w, parch_h };
    if (parchment_tex) {
        SDL_RenderCopy(renderer, parchment_tex, NULL, &parchRect); // Dessine le parchemin en arrière-plan
    } else {
        SDL_SetRenderDrawColor(renderer, 210, 180, 140, 255); // Couleur de fond sable
        SDL_RenderFillRect(renderer, &parchRect); // Dessine un rectangle de fond si la texture n'est pas disponible
    }

    // Title: 'Ville'
    if (menu_font && cm->selected_city) { 
        SDL_Color dark = {20,20,20,255};
        SDL_Surface* sTitle = TTF_RenderUTF8_Blended(menu_font, "Ville", dark); // Titre du menu
        if (sTitle) {
            SDL_Texture* tTitle = SDL_CreateTextureFromSurface(renderer, sTitle); // Crée une texture à partir de la surface du texte
            SDL_Rect dst = { parch_x + 20, parch_y + 20, sTitle->w, sTitle->h };
            SDL_RenderCopy(renderer, tTitle, NULL, &dst);
            SDL_DestroyTexture(tTitle);
            SDL_FreeSurface(sTitle);
        }

        // Stats lines
        char buf[128];
        int line = 0;
        snprintf(buf, sizeof(buf), "Population: %d", cm->selected_city->population);
        SDL_Surface* s1 = TTF_RenderUTF8_Blended(menu_font, buf, dark);
        if (s1) {
            SDL_Texture* t1 = SDL_CreateTextureFromSurface(renderer, s1);
            SDL_Rect d1 = { parch_x + 20, parch_y + 60 + line * 28, s1->w, s1->h };
            SDL_RenderCopy(renderer, t1, NULL, &d1);
            SDL_DestroyTexture(t1);
            SDL_FreeSurface(s1);
        }
        line++;

        snprintf(buf, sizeof(buf), "Nourriture/tour: %d (stock: %d)", cm->selected_city->food_tour, cm->selected_city->food_total);
        SDL_Surface* s2 = TTF_RenderUTF8_Blended(menu_font, buf, dark);
        if (s2) {
            SDL_Texture* t2 = SDL_CreateTextureFromSurface(renderer, s2);
            SDL_Rect d2 = { parch_x + 20, parch_y + 60 + line * 28, s2->w, s2->h };
            SDL_RenderCopy(renderer, t2, NULL, &d2);
            SDL_DestroyTexture(t2);
            SDL_FreeSurface(s2);
        }
        line++;

        snprintf(buf, sizeof(buf), "Production/tour: %d (stock: %d)", cm->selected_city->production_tour, cm->selected_city->production);
        SDL_Surface* s3 = TTF_RenderUTF8_Blended(menu_font, buf, dark);
        if (s3) {
            SDL_Texture* t3 = SDL_CreateTextureFromSurface(renderer, s3);
            SDL_Rect d3 = { parch_x + 20, parch_y + 60 + line * 28, s3->w, s3->h };
            SDL_RenderCopy(renderer, t3, NULL, &d3);
            SDL_DestroyTexture(t3);
            SDL_FreeSurface(s3);
        }
        line++;

        snprintf(buf, sizeof(buf), "Science/tour: %d", cm->selected_city->science_tour);
        SDL_Surface* s4 = TTF_RenderUTF8_Blended(menu_font, buf, dark);
        if (s4) {
            SDL_Texture* t4 = SDL_CreateTextureFromSurface(renderer, s4);
            SDL_Rect d4 = { parch_x + 20, parch_y + 60 + line * 28, s4->w, s4->h };
            SDL_RenderCopy(renderer, t4, NULL, &d4);
            SDL_DestroyTexture(t4);
            SDL_FreeSurface(s4);
        }
        line++;

        snprintf(buf, sizeof(buf), "Or/tour: %d", cm->selected_city->or_tour);
        SDL_Surface* s5 = TTF_RenderUTF8_Blended(menu_font, buf, dark);
        if (s5) {
            SDL_Texture* t5 = SDL_CreateTextureFromSurface(renderer, s5);
            SDL_Rect d5 = { parch_x + 20, parch_y + 60 + line * 28, s5->w, s5->h };
            SDL_RenderCopy(renderer, t5, NULL, &d5);
            SDL_DestroyTexture(t5);
            SDL_FreeSurface(s5);
        }
    }

}
