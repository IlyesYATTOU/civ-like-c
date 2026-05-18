#include "ui.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <string.h>

static TTF_Font* menu_font = NULL;
static SDL_Texture* menu_tuile_tex = NULL;
static SDL_Texture* resources_panel_tex = NULL;

static void render_text_line(SDL_Renderer* renderer, int x, int y, SDL_Color color, const char* text) {
    if (!menu_font || !renderer || !text) {
        return;
    }

    SDL_Surface* surface = TTF_RenderUTF8_Blended(menu_font, text, color);
    if (!surface) {
        return;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture) {
        SDL_Rect dst = { x, y, surface->w, surface->h };
        SDL_RenderCopy(renderer, texture, NULL, &dst);
        SDL_DestroyTexture(texture);
    }

    SDL_FreeSurface(surface);
}

static void render_resources_panel(App* app, Game* game) {
    if (!app || !app->renderer) {
        return;
    }

    SDL_Renderer* renderer = app->renderer;
    int w, h;
    SDL_GetWindowSize(app->window, &w, &h);

    int panel_w = 290;
    int panel_h = 120;
    int panel_x = w - panel_w - 16;
    int panel_y = 16;

    if (panel_x < 0) {
        panel_x = 0;
    }

    SDL_Rect panel_rect = { panel_x, panel_y, panel_w, panel_h };
    if (resources_panel_tex) {
        SDL_RenderCopy(renderer, resources_panel_tex, NULL, &panel_rect);
    } else {
        SDL_SetRenderDrawColor(renderer, 32, 28, 22, 255);
        SDL_RenderFillRect(renderer, &panel_rect);
    }

    SDL_Color light = {245, 238, 220, 255};
    SDL_Color accent = {233, 196, 106, 255};

    render_text_line(renderer, panel_x + 20, panel_y + 16, accent, "Resources");
    if (game) {
        char buf[128];
        snprintf(buf, sizeof(buf), "Or: %d", game->or_total);
        render_text_line(renderer, panel_x + 20, panel_y + 46, light, buf);
        snprintf(buf, sizeof(buf), "Science: %d", game->science_totale);
        render_text_line(renderer, panel_x + 20, panel_y + 68, light, buf);
        snprintf(buf, sizeof(buf), "Tour: %d", game->tour);
        render_text_line(renderer, panel_x + 20, panel_y + 90, light, buf);
    }
}

int Citymenu_Init(Citymenu* cm, App* app) {
    if (!cm) return 0;
    cm->visible = 0;
    cm->selected_city = NULL;
    cm->selected_unit = NULL;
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
    if (menu_tuile_tex == NULL && app != NULL && app->renderer != NULL) {
        menu_tuile_tex = IMG_LoadTexture(app->renderer, "static/Ui/menuTuileOpen.png");
        if (!menu_tuile_tex) {
            menu_tuile_tex = IMG_LoadTexture(app->renderer, "static/Ui/menuTuile.png");
        }
        if (!menu_tuile_tex) {
            fprintf(stderr, "Warning: failed to load tile menu texture: %s\n", IMG_GetError());
        }
    }
    if (resources_panel_tex == NULL && app != NULL && app->renderer != NULL) {
        resources_panel_tex = IMG_LoadTexture(app->renderer, "static/Ui/resourcesPanel.png");
        if (!resources_panel_tex) {
            fprintf(stderr, "Warning: failed to load resources panel texture: %s\n", IMG_GetError());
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
    if (menu_tuile_tex) {
        SDL_DestroyTexture(menu_tuile_tex);
        menu_tuile_tex = NULL;
    }
    if (resources_panel_tex) {
        SDL_DestroyTexture(resources_panel_tex);
        resources_panel_tex = NULL;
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
                cm->selected_unit = NULL;
                return 1;
            case SDLK_RETURN:
            case SDLK_KP_ENTER:
                // Actions basiques: 0 => produire une unité, 1 => construire un batiment
                if (!cm->selected_city) {
                    if (cm->selected_unit) {
                        printf("SDL: Unite selectionnee id=%d\n", cm->selected_unit->id);
                    }
                    cm->visible = 0;
                    cm->selected_city = NULL;
                    cm->selected_unit = NULL;
                    return 1;
                }
                if (cm->selection == 0) {
                    // Placeholder: marquer la ville pour création d'unité
                    // TODO: ouvrir le menu de création d'unité SDL
                    printf("SDL: Demande produire unité pour la ville id=%d\n", cm->selected_city ? cm->selected_city->id : -1);
                } else {
                    printf("SDL: Demande construire batiment pour la ville id=%d\n", cm->selected_city ? cm->selected_city->id : -1);
                }
                cm->visible = 0;
                cm->selected_city = NULL;
                cm->selected_unit = NULL;
                return 1;
        }
    }

        if (event->type == SDL_MOUSEBUTTONDOWN) {
            cm->visible = 0;
            cm->selected_city = NULL;
            cm->selected_unit = NULL;
            return 1;
        }
    return 0;
}

void Citymenu_Render(App* app, Map* map, Camera* cam, Citymenu* cm, Game* game) {
    render_resources_panel(app, game);

    if (!cm || !cm->visible || (!cm->selected_city && !cm->selected_unit)) return;
    if (!app || !app->renderer || !app->window) return;

    SDL_Renderer* renderer = app->renderer;
    int w, h;
    SDL_GetWindowSize(app->window, &w, &h);

   
    (void)cam;
    (void)map;
   
    int parch_w = 360;
    int parch_h = h - 80;
    int parch_x = 16;
    int parch_y = 40;

    SDL_Rect parchRect = { parch_x, parch_y, parch_w, parch_h };
    if (menu_tuile_tex) {
        SDL_RenderCopy(renderer, menu_tuile_tex, NULL, &parchRect);
    } else {
        SDL_SetRenderDrawColor(renderer, 45, 38, 25, 255);
        SDL_RenderFillRect(renderer, &parchRect);
    }

    SDL_Color dark = {20,20,20,255};
    int line = 0;

    if (cm->selected_city && cm->selected_unit) {
        render_text_line(renderer, parch_x + 20, parch_y + 20, dark, "Tuile");
    } else if (cm->selected_city) {
        render_text_line(renderer, parch_x + 20, parch_y + 20, dark, "Ville");
    } else {
        render_text_line(renderer, parch_x + 20, parch_y + 20, dark, "Unite");
    }

    if (cm->selected_city) {
        char buf[128];
        line = 1;
        render_text_line(renderer, parch_x + 20, parch_y + 50, dark, "Ville");

        snprintf(buf, sizeof(buf), "Population: %d", cm->selected_city->population);
        render_text_line(renderer, parch_x + 20, parch_y + 50 + line * 24, dark, buf);
        line++;

        snprintf(buf, sizeof(buf), "Nourriture/tour: %d (stock: %d)", cm->selected_city->food_tour, cm->selected_city->food_total);
        render_text_line(renderer, parch_x + 20, parch_y + 50 + line * 24, dark, buf);
        line++;

        snprintf(buf, sizeof(buf), "Production/tour: %d (stock: %d)", cm->selected_city->production_tour, cm->selected_city->production);
        render_text_line(renderer, parch_x + 20, parch_y + 50 + line * 24, dark, buf);
        line++;

        snprintf(buf, sizeof(buf), "Science/tour: %d", cm->selected_city->science_tour);
        render_text_line(renderer, parch_x + 20, parch_y + 50 + line * 24, dark, buf);
        line++;

        snprintf(buf, sizeof(buf), "Or/tour: %d", cm->selected_city->or_tour);
        render_text_line(renderer, parch_x + 20, parch_y + 50 + line * 24, dark, buf);
        line++;
    }

    if (cm->selected_unit) {
        char buf[128];
        int unit_base_y = parch_y + 50 + (cm->selected_city ? (line + 1) * 24 : 0);

        render_text_line(renderer, parch_x + 20, unit_base_y, dark, "Unite");
        snprintf(buf, sizeof(buf), "Nom: %s", cm->selected_unit->name);
        render_text_line(renderer, parch_x + 20, unit_base_y + 24, dark, buf);
        snprintf(buf, sizeof(buf), "HP: %d", cm->selected_unit->hp);
        render_text_line(renderer, parch_x + 20, unit_base_y + 48, dark, buf);
        snprintf(buf, sizeof(buf), "Attaque: %d", cm->selected_unit->attack);
        render_text_line(renderer, parch_x + 20, unit_base_y + 72, dark, buf);
        snprintf(buf, sizeof(buf), "Defense: %d", cm->selected_unit->defense);
        render_text_line(renderer, parch_x + 20, unit_base_y + 96, dark, buf);
        snprintf(buf, sizeof(buf), "PM: %d/%d", cm->selected_unit->pm, cm->selected_unit->pm_max);
        render_text_line(renderer, parch_x + 20, unit_base_y + 120, dark, buf);
    }

}
