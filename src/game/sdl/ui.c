#include "ui.h"
#include <stdio.h>

static void Citymenu_Layout(Citymenu* cm, App* app) {
    int w, h;
    SDL_GetWindowSize(app->window, &w, &h);

    float scale_x = (float)w / 800.0f;
    float scale_y = (float)h / 600.0f;

    int x1 = (int)(60 * scale_x);
    int y1 = (int)(470 * scale_y);
    int x2 = (int)(204 * scale_x);
    int y2 = (int)(124 * scale_y);

    int panel_x = (x1 < x2) ? x1 : x2;
    int panel_y = (y1 < y2) ? y1 : y2;

    int panel_w = abs(x2 - x1);
    int panel_h = abs(y2 - y1);

    cm->panel = (SDL_Rect){ panel_x, panel_y, panel_w, panel_h };

    int padding_x = (int)(18 * scale_x);
    int padding_y = (int)(18 * scale_y);
    int gap = (int)(10 * scale_y);
    int button_h = (int)(44 * scale_y);
    int button_w = cm->panel.w - 2 * padding_x;
    int start_y = cm->panel.y + cm->panel.h - padding_y - cm->button_count * (button_h + gap);
    int min_y = cm->panel.y + (int)(165 * scale_y);
    if (start_y < min_y) {
        start_y = min_y;
    }

    for (int i = 0; i < cm->button_count; i++) {
        cm->buttons[i].rect = (SDL_Rect){
            cm->panel.x + padding_x,
            start_y + i * (button_h + gap),
            button_w,
            button_h
        };
    }
}

void Citymenu_AddButton(Citymenu* cm, const char* label, CitymenuAction action) {
    if (cm == NULL || label == NULL) {
        return;
    }

    if (cm->button_count >= CITYMENU_MAX_BUTTONS) {
        return;
    }

    cm->buttons[cm->button_count].rect = (SDL_Rect){0, 0, 0, 0};
    cm->buttons[cm->button_count].label = label;
    cm->buttons[cm->button_count].action = action;
    cm->button_count++;
}

int Citymenu_Init(Citymenu* cm, App* app)
{
    if (cm == NULL || app == NULL) {
        return 0;
    }

    cm->visible = 0;
    cm->selected_city = NULL;
    cm->selection = CITYMENU_ACTION_NONE;
    cm->button_count = 0;
    cm->panel = (SDL_Rect){0, 0, 0, 0};
    cm->font = NULL;
    cm->background = NULL; 

    cm->background = IMG_LoadTexture(app->renderer, "static/ui/menuTuile.png");
    if (cm->background == NULL) {
        return 0;
    }

    cm->font = TTF_OpenFont("static/fonts/CitadelOfBlackrose.ttf", 24);
    if (cm->font == NULL) {
        return 0;
    }

    Citymenu_AddButton(cm, "Produire une unite", CITYMENU_ACTION_TRAIN_UNIT);
    Citymenu_AddButton(cm, "Construire un batiment", CITYMENU_ACTION_BUILDING);
    Citymenu_AddButton(cm, "Fermer", CITYMENU_ACTION_CLOSE);

    Citymenu_Layout(cm, app);
    return 1;
}

void Citymenu_Destroy(Citymenu* cm)
{
    if (cm == NULL) {
        return;
    }

    if (cm->background != NULL) {
        SDL_DestroyTexture(cm->background);
        cm->background = NULL;
    }

    if (cm->font != NULL) {
        TTF_CloseFont(cm->font);
        cm->font = NULL;
    }
}

static void render_background(SDL_Renderer *renderer, SDL_Texture *texture) {
    if (renderer == NULL || texture == NULL) {
        return;
    }
    SDL_RenderCopy(renderer, texture, NULL, NULL);
}


static void render_text(SDL_Renderer *renderer, TTF_Font *font, int x, int y, SDL_Color color, const char *text)
{
    if (renderer == NULL || font == NULL || text == NULL) {
        return;
    }

    SDL_Surface *surface = TTF_RenderText_Solid(font, text, color);
    if (surface == NULL) {
        return;
    }

    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture == NULL) {
        SDL_FreeSurface(surface);
        return;
    }

    int w, h;
    SDL_GetRendererOutputSize(renderer, &w, &h);
    float scale_x = (float)w / 800.0f;
    float scale_y = (float)h / 600.0f;

    SDL_Rect dest = {x, y, (int)(surface->w * scale_x), (int)(surface->h * scale_y)};
    SDL_RenderCopy(renderer, texture, NULL, &dest);

    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

static void render_button(SDL_Renderer *renderer, TTF_Font *font, const CitymenuButton *button, int selected)
{
    if (renderer == NULL || font == NULL || button == NULL) {
        return;
    }

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    if (selected) {
        SDL_SetRenderDrawColor(renderer, 70, 90, 120, 240);
    } else {
        SDL_SetRenderDrawColor(renderer, 45, 45, 70, 230);
    }
    SDL_RenderFillRect(renderer, &button->rect);

    SDL_Color white = {255, 255, 255, 255};
    SDL_Surface *surface = TTF_RenderText_Solid(font, button->label, white);
    if (surface == NULL) {
        return;
    }

    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture == NULL) {
        SDL_FreeSurface(surface);
        return;
    }

    int text_w, text_h;
    SDL_QueryTexture(texture, NULL, NULL, &text_w, &text_h);

    int w, h;
    SDL_GetRendererOutputSize(renderer, &w, &h);
    float scale_x = (float)w / 800.0f;
    float scale_y = (float)h / 600.0f;

    text_w = (int)(text_w * scale_x);
    text_h = (int)(text_h * scale_y);

    SDL_Rect dest = {
        button->rect.x + (button->rect.w - text_w) / 2,
        button->rect.y + (button->rect.h - text_h) / 2,
        text_w,
        text_h
    };
    SDL_RenderCopy(renderer, texture, NULL, &dest);

    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

void Citymenu_Render(App* app, Map* map, Camera* cam, Citymenu* cm, Game* game)
{
    (void)map;
    (void)cam;

    if (app == NULL || cm == NULL || game == NULL) {
        return;
    }

    if (!cm->visible || cm->font == NULL || cm->button_count <= 0) {
        return;
    }

    Citymenu_Layout(cm, app);

    SDL_Renderer* renderer = app->renderer;
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    render_background(renderer, cm->background);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 85);
    SDL_RenderFillRect(renderer, &cm->panel);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 70);
    SDL_RenderDrawRect(renderer, &cm->panel);

    SDL_Color white = {255, 255, 255, 255};
    SDL_Color muted = {220, 220, 220, 255};
    char buf[128];

    int w, h;
    SDL_GetRendererOutputSize(renderer, &w, &h);
    float scale_x = (float)w / 800.0f;
    float scale_y = (float)h / 600.0f;

    render_text(renderer, cm->font, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(18 * scale_y), white, "Menu de ville");

    if (cm->selected_city != NULL) {
        snprintf(buf, sizeof(buf), "Population : %d", cm->selected_city->population);
        render_text(renderer, cm->font, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(58 * scale_y), white, buf);

        snprintf(buf, sizeof(buf), "Production : %d", cm->selected_city->production_tour);
        render_text(renderer, cm->font, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(94 * scale_y), muted, buf);

        snprintf(buf, sizeof(buf), "Science : %d", cm->selected_city->science_tour);
        render_text(renderer, cm->font, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(130 * scale_y), muted, buf);

        snprintf(buf, sizeof(buf), "Or : %d", cm->selected_city->or_tour);
        render_text(renderer, cm->font, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(166 * scale_y), muted, buf);

        snprintf(buf, sizeof(buf), "Defense : %d", cm->selected_city->defense);
        render_text(renderer, cm->font, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(202 * scale_y), muted, buf);
    } else {
        render_text(renderer, cm->font, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(58 * scale_y), white, "Aucune ville selectionnee");
    }

    snprintf(buf, sizeof(buf), "Or total : %d", game->or_total);
    render_text(renderer, cm->font, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(245 * scale_y), white, buf);

    snprintf(buf, sizeof(buf), "Science totale : %d", game->science_totale);
    render_text(renderer, cm->font, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(280 * scale_y), muted, buf);

    render_text(renderer, cm->font, cm->panel.x + 20, cm->panel.y + 320, white, "Actions");

    for (int i = 0; i < cm->button_count; i++) {
        int selected = (cm->selection == cm->buttons[i].action);
        render_button(renderer, cm->font, &cm->buttons[i], selected);
    }
}

int Citymenu_HandleEvent(SDL_Event* event, Citymenu* cm, Map* map, Game* game)
{
    (void)map;
    (void)game;

    if (event == NULL || cm == NULL || cm->button_count <= 0) {
        return 0;
    }

    if (event->type != SDL_MOUSEBUTTONDOWN) {
        return 0;
    }

    SDL_Point point = {event->button.x, event->button.y};
    for (int i = 0; i < cm->button_count; i++) {
        if (SDL_PointInRect(&point, &cm->buttons[i].rect)) {
            cm->selection = cm->buttons[i].action;
            if (cm->buttons[i].action == CITYMENU_ACTION_CLOSE) {
                cm->visible = 0;
                cm->selected_city = NULL;
            }
            return 1;
        }
    }

    return 0;
}
