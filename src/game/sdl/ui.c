#include "ui.h"
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <string.h>

float ui_scale = 1.0f;
float ui_scale_x = 1.0f;
float ui_scale_y = 1.0f;

static TTF_Font* menu_font = NULL;
static SDL_Texture* menu_tuile_tex = NULL;
static SDL_Texture* resources_panel_tex = NULL;

#define UI_X(v) ((int)((v) * ui_scale_x))
#define UI_Y(v) ((int)((v) * ui_scale_y))
#define UI(v) ((int)((v) * ui_scale))

static void render_texture_preserve_aspect(SDL_Renderer* renderer, SDL_Texture* tex, SDL_Rect dest) {
    if (!renderer || !tex) return;

    int tw = 0;
    int th = 0;
    if (SDL_QueryTexture(tex, NULL, NULL, &tw, &th) != 0 || tw <= 0 || th <= 0) {
        SDL_RenderCopy(renderer, tex, NULL, &dest);
        return;
    }

    float aspect = (float)tw / (float)th;
    int new_w = dest.w;
    int new_h = (int)(new_w / aspect);

    if (new_h > dest.h) {
        new_h = dest.h;
        new_w = (int)(new_h * aspect);
    }

    SDL_Rect dst = {
        dest.x + (dest.w - new_w) / 2,
        dest.y + (dest.h - new_h) / 2,
        new_w,
        new_h
    };

    SDL_RenderCopy(renderer, tex, NULL, &dst);
}

void update_ui_scale(SDL_Renderer* renderer) {
    int rw, rh;
    SDL_GetRendererOutputSize(renderer, &rw, &rh);

    ui_scale_x = (float)rw / BASE_WIDTH;
    ui_scale_y = (float)rh / BASE_HEIGHT;

    // Scale principal utilisé pour textes/marges
    ui_scale = ui_scale_y;

    // Empêche une UI trop petite
    if (ui_scale < 0.6f) {
        ui_scale = 0.6f;
    }
}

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

    update_ui_scale(renderer);

    int w, h;
    SDL_GetRendererOutputSize(renderer, &w, &h);

    int panel_w = UI(290);
    int panel_h = UI(120);

    int panel_x = w - panel_w - UI(16);
    int panel_y = UI(16);

    if (panel_x < 0) {
        panel_x = 0;
    }

    SDL_Rect panel_rect = {
        panel_x,
        panel_y,
        panel_w,
        panel_h
    };

    if (resources_panel_tex) {
        render_texture_preserve_aspect(renderer, resources_panel_tex, panel_rect);
    } else {
        SDL_SetRenderDrawColor(renderer, 32, 28, 22, 255);
        SDL_RenderFillRect(renderer, &panel_rect);
    }

    SDL_Color light = {245, 238, 220, 255};
    SDL_Color accent = {233, 196, 106, 255};

    render_text_line(
        renderer,
        panel_x + UI(20),
        panel_y + UI(16),
        accent,
        "Resources"
    );

    if (game) {
        char buf[128];

        snprintf(buf, sizeof(buf), "Or: %d", game->or_total);
        render_text_line(
            renderer,
            panel_x + UI(20),
            panel_y + UI(46),
            light,
            buf
        );

        snprintf(buf, sizeof(buf), "Science: %d", game->science_totale);
        render_text_line(
            renderer,
            panel_x + UI(20),
            panel_y + UI(68),
            light,
            buf
        );

        snprintf(buf, sizeof(buf), "Tour: %d", game->tour);
        render_text_line(
            renderer,
            panel_x + UI(20),
            panel_y + UI(90),
            light,
            buf
        );
    }
}

int Citymenu_Init(Citymenu* cm, App* app) {
    if (!cm) {
        return 0;
    }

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

    if (app != NULL && app->renderer != NULL) {
        if (menu_tuile_tex == NULL) {
            menu_tuile_tex = IMG_LoadTexture(app->renderer, "static/ui/menuTuileOpen.png");
            if (!menu_tuile_tex) {
                fprintf(stderr,"Erreur menu Tuile %s\n", IMG_GetError());
                menu_tuile_tex = IMG_LoadTexture(app->renderer, "static/ui/menuTuile.png");
            }
        }

        if (resources_panel_tex == NULL) {
            resources_panel_tex = IMG_LoadTexture(app->renderer, "static/ui/resourcesPanel.png");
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
    (void)map;
    (void)game;

    if (!cm || !cm->visible || !event) {
        return 0;
    }

    if (event->type == SDL_KEYDOWN) {
        switch (event->key.keysym.sym) {
            case SDLK_ESCAPE:
                cm->visible = 0;
                cm->selected_city = NULL;
                cm->selected_unit = NULL;
                return 1;
            case SDLK_UP:
                cm->list_selection = (cm->list_selection + 2) % 3;
                return 1;
            case SDLK_DOWN:
                cm->list_selection = (cm->list_selection + 1) % 3;
                return 1;
            case SDLK_RETURN:
            case SDLK_KP_ENTER:
                cm->visible = 0;
                cm->selected_city = NULL;
                cm->selected_unit = NULL;
                return 1;
            default:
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

    if (!cm || !cm->visible || (!cm->selected_city && !cm->selected_unit)) {
        return;
    }

    if (!app || !app->renderer || !app->window) {
        return;
    }

    SDL_Renderer* renderer = app->renderer;

    update_ui_scale(renderer);

    int w, h;
    SDL_GetRendererOutputSize(renderer, &w, &h);

    (void)cam;
    (void)map;

    // Afficher le menu en plein écran (s'adapte à la résolution du renderer)
    int parch_w = w;
    int parch_h = h;

    int parch_x = 0;
    int parch_y = 0;

    SDL_Rect parchRect = {
        parch_x,
        parch_y,
        parch_w,
        parch_h
    };

    if (menu_tuile_tex) {
        SDL_SetRenderDrawColor(renderer,45,38,25,255);
        render_texture_preserve_aspect(renderer,menu_tuile_tex,parchRect);
    } else {
        SDL_SetRenderDrawColor(renderer, 45, 38, 25, 255);
        SDL_RenderFillRect(renderer, &parchRect);
    }
    SDL_SetRenderDrawColor(renderer,0,0,0,255);

    SDL_Color dark = {20,20,20,255};

    int line = 0;

    if (cm->selected_city && cm->selected_unit) {
        render_text_line(renderer,
            parch_x + UI(20),
            parch_y + UI(20),
            dark,
            "Tuile");
    }
    else if (cm->selected_city) {
        render_text_line(renderer,
            parch_x + UI(20),
            parch_y + UI(20),
            dark,
            "Ville");
    }
    else {
        render_text_line(renderer,
            parch_x + UI(20),
            parch_y + UI(20),
            dark,
            "Unite");
    }

    if (cm->selected_city) {

        char buf[128];

        line = 1;

        render_text_line(
            renderer,
            parch_x + UI(20),
            parch_y + UI(50),
            dark,
            "Ville"
        );

        snprintf(buf, sizeof(buf),
            "Population: %d",
            cm->selected_city->population);

        render_text_line(
            renderer,
            parch_x + UI(20),
            parch_y + UI(50 + line * 24),
            dark,
            buf
        );

        line++;

        snprintf(buf, sizeof(buf),
            "Nourriture/tour: %d (stock: %d)",
            cm->selected_city->food_tour,
            cm->selected_city->food_total);

        render_text_line(
            renderer,
            parch_x + UI(20),
            parch_y + UI(50 + line * 24),
            dark,
            buf
        );

        line++;

        snprintf(buf, sizeof(buf),
            "Production/tour: %d (stock: %d)",
            cm->selected_city->production_tour,
            cm->selected_city->production);

        render_text_line(
            renderer,
            parch_x + UI(20),
            parch_y + UI(50 + line * 24),
            dark,
            buf
        );

        line++;

        snprintf(buf, sizeof(buf),
            "Science/tour: %d",
            cm->selected_city->science_tour);

        render_text_line(
            renderer,
            parch_x + UI(20),
            parch_y + UI(50 + line * 24),
            dark,
            buf
        );

        line++;

        snprintf(buf, sizeof(buf),
            "Or/tour: %d",
            cm->selected_city->or_tour);

        render_text_line(
            renderer,
            parch_x + UI(20),
            parch_y + UI(50 + line * 24),
            dark,
            buf
        );

        line++;
    }

    if (cm->selected_unit) {

        char buf[128];

        int unit_base_y =
            parch_y + UI(50) +
            (cm->selected_city ? UI((line + 1) * 24) : 0);

        render_text_line(
            renderer,
            parch_x + UI(20),
            unit_base_y,
            dark,
            "Unite"
        );

        snprintf(buf, sizeof(buf),
            "Nom: %s",
            cm->selected_unit->name);

        render_text_line(
            renderer,
            parch_x + UI(20),
            unit_base_y + UI(24),
            dark,
            buf
        );

        snprintf(buf, sizeof(buf),
            "HP: %d",
            cm->selected_unit->hp);

        render_text_line(
            renderer,
            parch_x + UI(20),
            unit_base_y + UI(48),
            dark,
            buf
        );

        snprintf(buf, sizeof(buf),
            "Attaque: %d",
            cm->selected_unit->attack);

        render_text_line(
            renderer,
            parch_x + UI(20),
            unit_base_y + UI(72),
            dark,
            buf
        );

        snprintf(buf, sizeof(buf),
            "Defense: %d",
            cm->selected_unit->defense);

        render_text_line(
            renderer,
            parch_x + UI(20),
            unit_base_y + UI(96),
            dark,
            buf
        );

        snprintf(buf, sizeof(buf),
            "PM: %d/%d",
            cm->selected_unit->pm,
            cm->selected_unit->pm_max);

        render_text_line(
            renderer,
            parch_x + UI(20),
            unit_base_y + UI(120),
            dark,
            buf
        );
    }
}