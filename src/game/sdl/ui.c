#include "ui.h"
#include "../unit.h"
#include "../cities.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

enum {
    UI_BASE_WIDTH = 800,
    UI_BASE_HEIGHT = 600,
    UI_LEFT_ZONE_X = 220,
    UI_RIGHT_ZONE_X = 405,
    UI_ZONE_Y = 80,
    UI_ZONE_W = 180,
    UI_ZONE_H = 440,
    UI_MENU_PAD_X = 10,
    UI_MENU_PAD_Y = 12,
    UI_MENU_GAP = 10,
    UI_MENU_BUTTON_H = 38,
    UI_MAIN_PANEL_X1 = 60,
    UI_MAIN_PANEL_Y1 = 500,
    UI_MAIN_PANEL_X2 = 204,
    UI_MAIN_PANEL_Y2 = 100,
    UI_MAIN_PAD_X = 18,
    UI_MAIN_PAD_Y = 18,
    UI_MAIN_BUTTON_H = 44,
    UI_MAIN_BUTTON_GAP = 10,
    UI_CARD_OFFSET_Y = 90,
    UI_ARROW_SIZE = 28,
    UI_ICON_SIZE = 50,
    UI_LINE_HEIGHT = 20,
    UI_LEFT_TEXT_PAD_Y = 35,
    UI_LEFT_DETAIL_Y = 40,
    UI_TEXT_SMALL_Y = 6,
    UI_TEXT_COST_Y = 26,
    UI_TEXT_STATS_Y = 48,
    UI_TEXT_DESC_Y = 68,
    UI_TEXT_WARN_Y = 92
};

typedef struct UiZones {
    SDL_Rect left;
    SDL_Rect right;
} UiZones;

static SDL_Rect ui_scaled_rect(float scale_x, float scale_y, int x, int y, int w, int h) {
    return (SDL_Rect){
        (int)(x * scale_x),
        (int)(y * scale_y),
        (int)(w * scale_x),
        (int)(h * scale_y)
    };
}

static UiZones ui_get_menu_zones(float scale_x, float scale_y) {
    UiZones zones;
    zones.left = ui_scaled_rect(scale_x, scale_y, UI_LEFT_ZONE_X, UI_ZONE_Y, UI_ZONE_W, UI_ZONE_H);
    zones.right = ui_scaled_rect(scale_x, scale_y, UI_RIGHT_ZONE_X, UI_ZONE_Y, UI_ZONE_W, UI_ZONE_H);
    return zones;
}

// static void ui_draw_menu_zones(SDL_Renderer* renderer, const UiZones* zones) { (si besoin pour redessiner proprement)
//     if (renderer == NULL || zones == NULL) {
//         return;
//     }
//     SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
//     SDL_SetRenderDrawColor(renderer, 25, 25, 45, 210);
//     SDL_RenderFillRect(renderer, &zones->left);
//     SDL_RenderFillRect(renderer, &zones->right);
//     SDL_SetRenderDrawColor(renderer, 200, 200, 210, 200);
//     SDL_RenderDrawRect(renderer, &zones->left);
//     SDL_RenderDrawRect(renderer, &zones->right);
// }

static SDL_Rect ui_get_main_panel_rect(float scale_x, float scale_y) {
    int x1 = (int)(UI_MAIN_PANEL_X1 * scale_x);
    int y1 = (int)(UI_MAIN_PANEL_Y1 * scale_y);
    int x2 = (int)(UI_MAIN_PANEL_X2 * scale_x);
    int y2 = (int)(UI_MAIN_PANEL_Y2 * scale_y);
    return (SDL_Rect){
        (x1 < x2) ? x1 : x2,
        (y1 < y2) ? y1 : y2,
        abs(x2 - x1),
        abs(y2 - y1)
    };
}

static CitymenuButton* Citymenu_FindButton(Citymenu* cm, CitymenuAction action) {
    if (cm == NULL) {
        return NULL;
    }
    for (int i = 0; i < cm->button_count; i++) {
        if (cm->buttons[i].action == action) {
            return &cm->buttons[i];
        }
    }
    return NULL;
}

static int city_has_building(const Ville* city, BuildingType type);
static int city_has_caserne(const Ville* city);

static int citymenu_unit_create_blocked(const Citymenu* cm) {
    if (cm == NULL || cm->selected_city == NULL) {
        return 1;
    }
    if (cm->selected_unit != NULL) {
        return 1;
    }
    return (cm->train_unit_type == GUERRIER && (cm->selected_city->batiments == NULL || !cm->selected_city->batiments->caserne));
}

static int citymenu_build_create_blocked(const Citymenu* cm) {
    if (cm == NULL || cm->selected_city == NULL) {
        return 1;
    }
    return city_has_building(cm->selected_city, cm->build_type);
}

static int citymenu_unit_actions_blocked(const Citymenu* cm) {
    return (cm == NULL || cm->selected_unit == NULL || cm->selected_unit->ally == 0);
}

static int citymenu_colonize_blocked(const Citymenu* cm) {
    if (citymenu_unit_actions_blocked(cm)) {
        return 1;
    }
    return cm->selected_unit->type != COLON;
}

static int citymenu_units_button_disabled(const Citymenu* cm, const Map* map) {
    if (cm == NULL || map == NULL) {
        return 1;
    }
    if (cm->selected_y < 0 || cm->selected_x < 0) {
        return 1;
    }
    Ville* city = map->cases[cm->selected_y][cm->selected_x].ville;
    Unit* unit = map->cases[cm->selected_y][cm->selected_x].unit;
    return (city == NULL && unit == NULL);
}

static int citymenu_button_disabled(const Citymenu* cm, const Map* map, CitymenuAction action) {
    if (cm == NULL) {
        return 1;
    }

    switch (action) {
        case CITYMENU_ACTION_UNITS:
            return citymenu_units_button_disabled(cm, map);
        case CITYMENU_ACTION_TRAIN_UNIT:
            return citymenu_unit_create_blocked(cm);
        case CITYMENU_ACTION_BUILD_CREATE:
            return citymenu_build_create_blocked(cm);
        case CITYMENU_ACTION_MOVE_UNIT:
        case CITYMENU_ACTION_ATTACK_UNIT:
            return citymenu_unit_actions_blocked(cm);
        case CITYMENU_ACTION_COLONIZE:
            return citymenu_colonize_blocked(cm);
        case CITYMENU_ACTION_TRAIN_PREV:
            return cm->train_unit_type <= COLON;
        case CITYMENU_ACTION_TRAIN_NEXT:
            return cm->train_unit_type >= GUERRIER;
        case CITYMENU_ACTION_BUILD_PREV:
            return cm->build_type <= BUILDING_GRENIER;
        case CITYMENU_ACTION_BUILD_NEXT:
            return cm->build_type >= BUILDING_MURAILLE;
        default:
            return 0;
    }
}

static Projet_type citymenu_unit_project_type(UnitType type) {
    return (type == COLON) ? Projet_Colon : Projet_Guerrier;
}

static Projet_type citymenu_building_project_type(BuildingType type) {
    switch (type) {
        case BUILDING_GRENIER: return Projet_Grenier;
        case BUILDING_ATELIER: return Projet_Atelier;
        case BUILDING_BIBLI: return Projet_Biblioteque;
        case BUILDING_MARCHE: return Projet_Marche;
        case BUILDING_CASERNE: return Projet_Caserne;
        case BUILDING_MURAILLE: return Projet_Muraille;
        default: return Projet_Grenier;
    }
}

static void citymenu_close(Citymenu* cm) {
    if (cm == NULL) {
        return;
    }
    cm->visible = 0;
    cm->selected_city = NULL;
    cm->selected_unit = NULL;
    cm->selected_x = -1;
    cm->selected_y = -1;
    cm->selection = CITYMENU_ACTION_NONE;
    Citymenu_SetState(cm, CITYMENU_STATE_MAIN);
}

static void citymenu_apply_action(Citymenu* cm, Map* map, Game* game, CitymenuAction action) {
    if (cm == NULL) {
        return;
    }

    cm->selection = action;
    switch (action) {
        case CITYMENU_ACTION_CLOSE:
            citymenu_close(cm);
            break;
        case CITYMENU_ACTION_UNITS:
            Citymenu_SetState(cm, CITYMENU_STATE_UNITS);
            break;
        case CITYMENU_ACTION_BUILDING:
            Citymenu_SetState(cm, CITYMENU_STATE_BUILDING);
            break;
        case CITYMENU_ACTION_BACK:
            Citymenu_SetState(cm, CITYMENU_STATE_MAIN);
            break;
        case CITYMENU_ACTION_MOVE_UNIT:
            Citymenu_SetState(cm, CITYMENU_STATE_MOVE);
            break;
        case CITYMENU_ACTION_ATTACK_UNIT:
            Citymenu_SetState(cm, CITYMENU_STATE_ATTACK);
            break;
        case CITYMENU_ACTION_COLONIZE:
            if (!citymenu_colonize_blocked(cm) && map != NULL && game != NULL) {
                if (city_create(game, map, cm->selected_y, cm->selected_x)) {
                    citymenu_close(cm);
                }
            }
            break;
        case CITYMENU_ACTION_TRAIN_PREV:
            if (cm->train_unit_type > COLON) {
                cm->train_unit_type = (UnitType)(cm->train_unit_type - 1);
            }
            break;
        case CITYMENU_ACTION_TRAIN_NEXT:
            if (cm->train_unit_type < GUERRIER) {
                cm->train_unit_type = (UnitType)(cm->train_unit_type + 1);
            }
            break;
        case CITYMENU_ACTION_TRAIN_UNIT:
            if (!citymenu_unit_create_blocked(cm)) {
                city_add_project(cm->selected_city, citymenu_unit_project_type(cm->train_unit_type));
                Citymenu_SetState(cm, CITYMENU_STATE_MAIN);
                cm->selection = CITYMENU_ACTION_NONE;
            }
            break;
        case CITYMENU_ACTION_BUILD_PREV:
            if (cm->build_type > BUILDING_GRENIER) {
                cm->build_type = (BuildingType)(cm->build_type - 1);
            }
            break;
        case CITYMENU_ACTION_BUILD_NEXT:
            if (cm->build_type < BUILDING_MURAILLE) {
                cm->build_type = (BuildingType)(cm->build_type + 1);
            }
            break;
        case CITYMENU_ACTION_BUILD_CREATE:
            if (!citymenu_build_create_blocked(cm)) {
                city_add_project(cm->selected_city, citymenu_building_project_type(cm->build_type));
                Citymenu_SetState(cm, CITYMENU_STATE_MAIN);
                cm->selection = CITYMENU_ACTION_NONE;
            }
            break;
        default:
            break;
    }
}

static void LayoutUnits(Citymenu* cm, int w, int h, float scale_x, float scale_y) {
    cm->panel = (SDL_Rect){ 0, 0, w, h };

    UiZones zones = ui_get_menu_zones(scale_x, scale_y);
    int pad_x = (int)(UI_MENU_PAD_X * scale_x);
    int pad_y = (int)(UI_MENU_PAD_Y * scale_y);
    int gap = (int)(UI_MENU_GAP * scale_y);
    int button_h = (int)(UI_MENU_BUTTON_H * scale_y);

    CitymenuButton* move_btn = Citymenu_FindButton(cm, CITYMENU_ACTION_MOVE_UNIT);
    CitymenuButton* attack_btn = Citymenu_FindButton(cm, CITYMENU_ACTION_ATTACK_UNIT);
    CitymenuButton* colonize_btn = Citymenu_FindButton(cm, CITYMENU_ACTION_COLONIZE);
    CitymenuButton* back_btn = Citymenu_FindButton(cm, CITYMENU_ACTION_BACK);
    CitymenuButton* close_btn = Citymenu_FindButton(cm, CITYMENU_ACTION_CLOSE);
    int left_button_y = zones.left.y + zones.left.h - (5 * button_h + 4 * gap + pad_y);
    if (move_btn) {
        move_btn->rect = (SDL_Rect){ zones.left.x + pad_x, left_button_y, zones.left.w - 2 * pad_x, button_h };
    }
    if (attack_btn) {
        attack_btn->rect = (SDL_Rect){ zones.left.x + pad_x, left_button_y + button_h + gap, zones.left.w - 2 * pad_x, button_h };
    }
    if (colonize_btn) {
        colonize_btn->rect = (SDL_Rect){ zones.left.x + pad_x, left_button_y + 2 * (button_h + gap), zones.left.w - 2 * pad_x, button_h };
    }
    if (back_btn) {
        back_btn->rect = (SDL_Rect){ zones.left.x + pad_x, left_button_y + 3 * (button_h + gap), zones.left.w - 2 * pad_x, button_h };
    }
    if (close_btn) {
        close_btn->rect = (SDL_Rect){ zones.left.x + pad_x, left_button_y + 4 * (button_h + gap), zones.left.w - 2 * pad_x, button_h };
    }

    int card_y = zones.right.y + (int)(UI_CARD_OFFSET_Y * scale_y);
    int arrow_w = (int)(UI_ARROW_SIZE * scale_x);
    int arrow_h = (int)(UI_ARROW_SIZE * scale_y);
    CitymenuButton* prev_btn = Citymenu_FindButton(cm, CITYMENU_ACTION_TRAIN_PREV);
    CitymenuButton* next_btn = Citymenu_FindButton(cm, CITYMENU_ACTION_TRAIN_NEXT);
    if (prev_btn) {
        prev_btn->rect = (SDL_Rect){ zones.right.x + pad_x, card_y + (int)(6 * scale_y), arrow_w, arrow_h };
    }
    if (next_btn) {
        next_btn->rect = (SDL_Rect){ zones.right.x + zones.right.w - pad_x - arrow_w, card_y + (int)(6 * scale_y), arrow_w, arrow_h };
    }

    CitymenuButton* train_btn = Citymenu_FindButton(cm, CITYMENU_ACTION_TRAIN_UNIT);
    if (train_btn) {
        train_btn->rect = (SDL_Rect){ zones.right.x + pad_x, zones.right.y + zones.right.h - (button_h + pad_y), zones.right.w - 2 * pad_x, button_h };
    }
}

static void LayoutBuilding(Citymenu* cm, int w, int h, float scale_x, float scale_y) {
    cm->panel = (SDL_Rect){ 0, 0, w, h };

    UiZones zones = ui_get_menu_zones(scale_x, scale_y);
    int pad_x = (int)(UI_MENU_PAD_X * scale_x);
    int pad_y = (int)(UI_MENU_PAD_Y * scale_y);
    int gap = (int)(UI_MENU_GAP * scale_y);
    int button_h = (int)(UI_MENU_BUTTON_H * scale_y);

    CitymenuButton* back_btn = Citymenu_FindButton(cm, CITYMENU_ACTION_BACK);
    CitymenuButton* close_btn = Citymenu_FindButton(cm, CITYMENU_ACTION_CLOSE);
    int left_button_y = zones.left.y + zones.left.h - (2 * button_h + gap + pad_y);
    if (back_btn) {
        back_btn->rect = (SDL_Rect){ zones.left.x + pad_x, left_button_y, zones.left.w - 2 * pad_x, button_h };
    }
    if (close_btn) {
        close_btn->rect = (SDL_Rect){ zones.left.x + pad_x, left_button_y + button_h + gap, zones.left.w - 2 * pad_x, button_h };
    }

    int card_y = zones.right.y + (int)(UI_CARD_OFFSET_Y * scale_y);
    int arrow_w = (int)(UI_ARROW_SIZE * scale_x);
    int arrow_h = (int)(UI_ARROW_SIZE * scale_y);
    CitymenuButton* prev_btn = Citymenu_FindButton(cm, CITYMENU_ACTION_BUILD_PREV);
    CitymenuButton* next_btn = Citymenu_FindButton(cm, CITYMENU_ACTION_BUILD_NEXT);
    if (prev_btn) {
        prev_btn->rect = (SDL_Rect){ zones.right.x + pad_x, card_y + (int)(6 * scale_y), arrow_w, arrow_h };
    }
    if (next_btn) {
        next_btn->rect = (SDL_Rect){ zones.right.x + zones.right.w - pad_x - arrow_w, card_y + (int)(6 * scale_y), arrow_w, arrow_h };
    }

    CitymenuButton* build_btn = Citymenu_FindButton(cm, CITYMENU_ACTION_BUILD_CREATE);
    if (build_btn) {
        build_btn->rect = (SDL_Rect){ zones.right.x + pad_x, zones.right.y + zones.right.h - (button_h + pad_y), zones.right.w - 2 * pad_x, button_h };
    }
}

static void LayoutMain(Citymenu* cm, int w, int h, float scale_x, float scale_y) {
    (void)w;
    (void)h;
    cm->panel = ui_get_main_panel_rect(scale_x, scale_y);

    int padding_x = (int)(UI_MAIN_PAD_X * scale_x);
    int padding_y = (int)(UI_MAIN_PAD_Y * scale_y);
    int gap = (int)(UI_MAIN_BUTTON_GAP * scale_y);
    int button_h = (int)(UI_MAIN_BUTTON_H * scale_y);
    int button_w = cm->panel.w - 2 * padding_x;

    if (cm->button_count >= 4) {
        int half_w = (button_w - gap) / 2;
        int start_y = cm->panel.y + cm->panel.h - padding_y - 3 * button_h - 2 * gap;

        cm->buttons[0].rect = (SDL_Rect){ cm->panel.x + padding_x, start_y, half_w, button_h };
        cm->buttons[1].rect = (SDL_Rect){ cm->panel.x + padding_x + half_w + gap, start_y, half_w, button_h };
        cm->buttons[2].rect = (SDL_Rect){ cm->panel.x + padding_x, start_y + button_h + gap, button_w, button_h };
        cm->buttons[3].rect = (SDL_Rect){ cm->panel.x + padding_x, start_y + 2 * (button_h + gap), button_w, button_h };

        for (int i = 4; i < cm->button_count; i++) {
            cm->buttons[i].rect = (SDL_Rect){0, 0, 0, 0};
        }
    } else {
        int start_y = cm->panel.y + cm->panel.h - padding_y - cm->button_count * (button_h + gap);
        int min_y = cm->panel.y + (int)(165 * scale_y);
        if (start_y < min_y) {
            start_y = min_y;
        }

        for (int i = 0; i < cm->button_count; i++) {
            cm->buttons[i].rect = (SDL_Rect){ cm->panel.x + padding_x, start_y + i * (button_h + gap), button_w, button_h };
        }
    }
}

static void Citymenu_Layout(Citymenu* cm, App* app) {
    int w, h;
    SDL_GetWindowSize(app->window, &w, &h);

    float scale_x = (float)w / UI_BASE_WIDTH;
    float scale_y = (float)h / UI_BASE_HEIGHT;

    if (cm->state == CITYMENU_STATE_UNITS) {
        LayoutUnits(cm, w, h, scale_x, scale_y);
        return;
    }

    if (cm->state == CITYMENU_STATE_BUILDING) {
        LayoutBuilding(cm, w, h, scale_x, scale_y);
        return;
    }

    LayoutMain(cm, w, h, scale_x, scale_y);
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

void Citymenu_SetState(Citymenu* cm, CitymenuState state) {
    if (!cm) return;
    cm->state = state;
    cm->button_count = 0;
    
    if (state == CITYMENU_STATE_MAIN) {
        Citymenu_AddButton(cm, "U", CITYMENU_ACTION_UNITS);
        Citymenu_AddButton(cm, "B", CITYMENU_ACTION_BUILDING);
        Citymenu_AddButton(cm, "Fermer", CITYMENU_ACTION_CLOSE);
    } else if (state == CITYMENU_STATE_UNITS) {
        Citymenu_AddButton(cm, "Deplacer", CITYMENU_ACTION_MOVE_UNIT);
        Citymenu_AddButton(cm, "Attaquer", CITYMENU_ACTION_ATTACK_UNIT);
        Citymenu_AddButton(cm, "Coloniser", CITYMENU_ACTION_COLONIZE);
        Citymenu_AddButton(cm, "<", CITYMENU_ACTION_TRAIN_PREV);
        Citymenu_AddButton(cm, ">", CITYMENU_ACTION_TRAIN_NEXT);
        Citymenu_AddButton(cm, "Creer", CITYMENU_ACTION_TRAIN_UNIT);
        Citymenu_AddButton(cm, "Retour", CITYMENU_ACTION_BACK);
        Citymenu_AddButton(cm, "Fermer", CITYMENU_ACTION_CLOSE);
    } else if (state == CITYMENU_STATE_BUILDING) {
        Citymenu_AddButton(cm, "<", CITYMENU_ACTION_BUILD_PREV);
        Citymenu_AddButton(cm, ">", CITYMENU_ACTION_BUILD_NEXT);
        Citymenu_AddButton(cm, "Construire", CITYMENU_ACTION_BUILD_CREATE);
        Citymenu_AddButton(cm, "Retour", CITYMENU_ACTION_BACK);
        Citymenu_AddButton(cm, "Fermer", CITYMENU_ACTION_CLOSE);
    } else if (state == CITYMENU_STATE_MOVE) {
        Citymenu_AddButton(cm, "Annuler", CITYMENU_ACTION_CLOSE);
    } else if (state == CITYMENU_STATE_ATTACK) {
        Citymenu_AddButton(cm, "Annuler", CITYMENU_ACTION_CLOSE);
    }
}

int Citymenu_Init(Citymenu* cm, App* app) {
    if (cm == NULL || app == NULL) {
        return 0;
    }

    cm->visible = 0;
    cm->selected_city = NULL;
    cm->selected_unit = NULL;
    cm->selected_x = -1;
    cm->selected_y = -1;
    cm->train_unit_type = COLON;
    cm->build_type = BUILDING_GRENIER;
    cm->selection = CITYMENU_ACTION_NONE;
    cm->panel = (SDL_Rect){0, 0, 0, 0};
    cm->font = NULL;
    cm->detail_font = NULL;
    cm->background = NULL;
    cm->main_sprite = NULL;

    cm->background = IMG_LoadTexture(app->renderer, "static/ui/menuTuile.png");
    if (cm->background == NULL) {
        return 0;
    }

    cm->main_sprite = IMG_LoadTexture(app->renderer, "static/ui/main_sprite.png");
    if (cm->main_sprite == NULL) {
        return 0;
    }

    cm->font = TTF_OpenFont("static/fonts/CitadelOfBlackrose.ttf", 24);
    if (cm->font == NULL) {
        return 0;
    }

    cm->detail_font = TTF_OpenFont("static/fonts/AppleGaramond.ttf", 20);
    if (cm->detail_font == NULL) {
        cm->detail_font = cm->font;
    }

    Citymenu_SetState(cm, CITYMENU_STATE_MAIN);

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

    if (cm->main_sprite != NULL) {
        SDL_DestroyTexture(cm->main_sprite);
        cm->main_sprite = NULL;
    }

    if (cm->font != NULL) {
        TTF_CloseFont(cm->font);
        cm->font = NULL;
    }

    if (cm->detail_font != NULL && cm->detail_font != cm->font) {
        TTF_CloseFont(cm->detail_font);
        cm->detail_font = NULL;
    }
}

static void render_background(SDL_Renderer *renderer, SDL_Texture *texture) {
    if (renderer == NULL || texture == NULL) {
        return;
    }
    SDL_RenderCopy(renderer, texture, NULL, NULL); // on le place en pleine ecran vu que le sprite est prevu a cet effet
}


static void render_text(SDL_Renderer *renderer, TTF_Font *font, int x, int y, SDL_Color color, const char *text) { // Affiche du texte à l'écran à la position (x, y) avec la couleur spécifiée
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

static void render_texture_scaled(SDL_Renderer *renderer, SDL_Texture *texture, SDL_Rect dest) {
    if (renderer == NULL || texture == NULL) {
        return;
    }
    SDL_RenderCopy(renderer, texture, NULL, &dest);
}

static int city_has_building(const Ville* city, BuildingType type) {
    if (city == NULL || city->batiments == NULL) {
        return 0;
    }
    switch (type) {
        case BUILDING_GRENIER: return city->batiments->grenier != 0;
        case BUILDING_ATELIER: return city->batiments->atelier != 0;
        case BUILDING_BIBLI: return city->batiments->biblioteque != 0;
        case BUILDING_MARCHE: return city->batiments->marche != 0;
        case BUILDING_CASERNE: return city->batiments->caserne != 0;
        case BUILDING_MURAILLE: return city->batiments->muraille != 0;
        default: return 0;
    }
}

static int city_has_caserne(const Ville* city) {
    if (city == NULL || city->batiments == NULL) {
        return 0;
    }
    return city->batiments->caserne != 0;
}

static void render_button(SDL_Renderer *renderer, TTF_Font *font, const CitymenuButton *button, int selected, int disabled)
{
    if (renderer == NULL || font == NULL || button == NULL) {
        return;
    }

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    if (disabled) {
        SDL_SetRenderDrawColor(renderer, 55, 55, 70, 200);
    } else if (selected) {
        SDL_SetRenderDrawColor(renderer, 70, 90, 120, 240);
    } else {
        SDL_SetRenderDrawColor(renderer, 45, 45, 70, 230);
    }
    SDL_RenderFillRect(renderer, &button->rect);

    SDL_Color white = disabled ? (SDL_Color){170, 170, 170, 255} : (SDL_Color){255, 255, 255, 255};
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

void Citymenu_Render(App* app, Map* map, Camera* cam, Citymenu* cm, Game* game) {
    (void)map;
    (void)cam;

    TTF_Font *lowerFont = cm->detail_font ? cm->detail_font : cm->font;

    if (app == NULL || cm == NULL || game == NULL) {
        return;
    }

    if (!cm->visible || cm->font == NULL || lowerFont == NULL || cm->button_count <= 0) {
        return;
    }

    if (cm->visible && cm->selected_city != NULL) {
    if (cm->selected_city->hp <= 0 || map->cases[cm->selected_y][cm->selected_x].ville != cm->selected_city) {
        citymenu_close(cm); // Remet selected_city à NULL et cache le menu
    }
    }

    Citymenu_Layout(cm, app);

    SDL_Renderer* renderer = app->renderer;
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    if (cm->state == CITYMENU_STATE_UNITS || cm->state == CITYMENU_STATE_BUILDING) {
        render_background(renderer, cm->main_sprite);
    } else {
        render_background(renderer, cm->background);
    }

    SDL_Color white = {255, 255, 255, 255};
    SDL_Color muted = {150, 150, 150, 150};
    char buf[128];

    int w, h;
    SDL_GetRendererOutputSize(renderer, &w, &h);
    float scale_x = (float)w / 800.0f;
    float scale_y = (float)h / 600.0f;

    if (cm->state == CITYMENU_STATE_MOVE) {
        render_text(renderer, cm->font, cm->panel.x + (int)(scale_x), cm->panel.y + (int)(20 * scale_y), white, "Deplacement");
        render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(70 * scale_y), white, "Selectionnez une");
        render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(95 * scale_y), white, "case de destination");
    } else if (cm->state == CITYMENU_STATE_ATTACK) {
        render_text(renderer, cm->font, cm->panel.x + (int)(scale_x), cm->panel.y + (int)(20 * scale_y), white, "Attaque");
        render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(70 * scale_y), white, "Selectionnez un");
        render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(95 * scale_y), white, "ennemi a attaquer");
    
    } else if (cm->state == CITYMENU_STATE_BUILDING) {
        UiZones zones = ui_get_menu_zones(scale_x, scale_y);

        int pad_x = (int)(UI_MENU_PAD_X * scale_x);
        int pad_y = (int)(UI_MENU_PAD_Y * scale_y);

        render_text(renderer, cm->font, zones.left.x + pad_x, zones.left.y + pad_y, white, "Batiments");

        if (cm->selected_city != NULL) {
            int list_y = zones.left.y + pad_y + (int)(UI_LEFT_TEXT_PAD_Y * scale_y);
            int any = 0;

            if (cm->selected_city->batiments) {
                if (cm->selected_city->batiments->grenier) {
                    render_text(renderer, lowerFont, zones.left.x + pad_x, list_y, white, "Grenier");
                    list_y += (int)(UI_LINE_HEIGHT * scale_y);
                    any = 1;
                }
                if (cm->selected_city->batiments->atelier) {
                    render_text(renderer, lowerFont, zones.left.x + pad_x, list_y, white, "Atelier");
                    list_y += (int)(UI_LINE_HEIGHT * scale_y);
                    any = 1;
                }
                if (cm->selected_city->batiments->biblioteque) {
                    render_text(renderer, lowerFont, zones.left.x + pad_x, list_y, white, "Biblio");
                    list_y += (int)(UI_LINE_HEIGHT * scale_y);
                    any = 1;
                }
                if (cm->selected_city->batiments->marche) {
                    render_text(renderer, lowerFont, zones.left.x + pad_x, list_y, white, "Marche");
                    list_y += (int)(UI_LINE_HEIGHT * scale_y);
                    any = 1;
                }
                if (cm->selected_city->batiments->caserne) {
                    render_text(renderer, lowerFont, zones.left.x + pad_x, list_y, white, "Caserne");
                    list_y += (int)(UI_LINE_HEIGHT * scale_y);
                    any = 1;
                }
                if (cm->selected_city->batiments->muraille) {
                    render_text(renderer, lowerFont, zones.left.x + pad_x, list_y, white, "Muraille");
                    list_y += (int)(UI_LINE_HEIGHT * scale_y);
                    any = 1;
                }
            }

            if (!any) {
                render_text(renderer, lowerFont, zones.left.x + pad_x, list_y, muted, "Aucun");
            }
        } else {
            render_text(renderer, lowerFont, zones.left.x + pad_x, zones.left.y + pad_y + (int)(UI_LEFT_TEXT_PAD_Y * scale_y), muted, "Aucune ville");
        }

        render_text(renderer, cm->font, zones.right.x + pad_x, zones.right.y + pad_y, white, "Construire");

        int card_y = zones.right.y + (int)(UI_CARD_OFFSET_Y * scale_y);
        SDL_Rect build_icon = {
            zones.right.x + (zones.right.w - (int)(UI_ICON_SIZE * scale_x)) / 2,
            card_y,
            (int)(UI_ICON_SIZE * scale_x),
            (int)(UI_ICON_SIZE * scale_y)
        };

        BuildingType btype = cm->build_type;
        if (btype < 0 || btype >= BUILDING_COUNT) {
            btype = BUILDING_GRENIER;
        }

        render_texture_scaled(renderer, app->house_textures[0], build_icon);

        const BuildingDef* def = &building_table[btype];
        const char* desc = "Batiment utilitaire pour la ville.";
        switch (btype) {
            case BUILDING_GRENIER: desc = "Augmente la nourriture et la croissance."; break;
            case BUILDING_ATELIER: desc = "Augmente la production de la ville."; break;
            case BUILDING_BIBLI: desc = "Augmente la science produite."; break;
            case BUILDING_MARCHE: desc = "Augmente l'or par tour."; break;
            case BUILDING_CASERNE: desc = "Permet l'entrainement militaire."; break;
            case BUILDING_MURAILLE: desc = "Renforce la defense de la ville."; break;
            default: break;
        }

        int already_built = city_has_building(cm->selected_city, btype);

        render_text(renderer, lowerFont, zones.right.x + pad_x, build_icon.y + build_icon.h + (int)(UI_TEXT_SMALL_Y * scale_y), white, def->name);
        snprintf(buf, sizeof(buf), "Cout : %d", def->cost);
        render_text(renderer, lowerFont, zones.right.x + pad_x, build_icon.y + build_icon.h + (int)(UI_TEXT_COST_Y * scale_y), muted, buf);
        snprintf(buf, sizeof(buf), "Entretien : %d", def->entretien);
        render_text(renderer, lowerFont, zones.right.x + pad_x, build_icon.y + build_icon.h + (int)(UI_TEXT_STATS_Y * scale_y), muted, buf);
        render_text(renderer, lowerFont, zones.right.x + pad_x, build_icon.y + build_icon.h + (int)(UI_TEXT_DESC_Y * scale_y), muted, desc);
        if (already_built) {
            render_text(renderer, lowerFont, zones.right.x + pad_x, build_icon.y + build_icon.h + (int)(UI_TEXT_WARN_Y * scale_y), muted, "Deja construit");
        }

    } else if (cm->state == CITYMENU_STATE_UNITS) {
        UiZones zones = ui_get_menu_zones(scale_x, scale_y);
    

        int pad_x = (int)(UI_MENU_PAD_X * scale_x);
        int pad_y = (int)(UI_MENU_PAD_Y * scale_y);

        render_text(renderer, cm->font, zones.left.x + pad_x, zones.left.y + pad_y, white, "Unite");

        int left_text_y = zones.left.y + pad_y + (int)(UI_LEFT_DETAIL_Y * scale_y);
        SDL_Rect unit_sprite_rect = {
            zones.left.x + pad_x,
            left_text_y,
            (int)(UI_ICON_SIZE * scale_x),
            (int)(UI_ICON_SIZE * scale_y)
        };

        if (cm->selected_unit != NULL) {
            const char* unit_name = (cm->selected_unit->type == COLON) ? "Colon" : "Guerrier";
            render_texture_scaled(renderer, app->unit_textures[0], unit_sprite_rect);
            snprintf(buf, sizeof(buf), "%s", unit_name);
            render_text(renderer, lowerFont, unit_sprite_rect.x + unit_sprite_rect.w + pad_x, left_text_y, white, buf);

            snprintf(buf, sizeof(buf), "PV : %d", cm->selected_unit->hp);
            render_text(renderer, lowerFont, zones.left.x + pad_x, left_text_y + (int)(60 * scale_y), muted, buf);

            snprintf(buf, sizeof(buf), "Attaque : %d", cm->selected_unit->attack);
            render_text(renderer, lowerFont, zones.left.x + pad_x, left_text_y + (int)(85 * scale_y), muted, buf);

            snprintf(buf, sizeof(buf), "Defense : %d", cm->selected_unit->defense);
            render_text(renderer, lowerFont, zones.left.x + pad_x, left_text_y + (int)(110 * scale_y), muted, buf);

            snprintf(buf, sizeof(buf), "PM : %d / %d", cm->selected_unit->pm, cm->selected_unit->pm_max);
            render_text(renderer, lowerFont, zones.left.x + pad_x, left_text_y + (int)(135 * scale_y), muted, buf);
        } else {
            render_text(renderer, lowerFont, zones.left.x + pad_x, left_text_y, white, "Aucune unite selectionnee");
        }

        render_text(renderer, cm->font, zones.right.x + pad_x, zones.right.y + pad_y, white, "Creer une unite");

        int card_y = zones.right.y + (int)(UI_CARD_OFFSET_Y * scale_y);
        SDL_Rect unit_sprite = {
            zones.right.x + (zones.right.w - (int)(UI_ICON_SIZE * scale_x)) / 2,
            card_y,
            (int)(UI_ICON_SIZE * scale_x),
            (int)(UI_ICON_SIZE * scale_y)
        };

        UnitType type = cm->train_unit_type;
        if (type < 0 || type >= NB_UNIT_TYPES) {
            type = COLON;
        }

        render_texture_scaled(renderer, app->unit_textures[0], unit_sprite);

        const UnitDef* def = &unit_table[type];
        const char* name = (type == COLON) ? "Colon" : "Guerrier";
        const char* desc = (type == COLON)
            ? "Unite civile, utile pour fonder une ville."
            : "Unite de combat de base, polyvalente.";

        render_text(renderer, lowerFont, zones.right.x + pad_x, unit_sprite.y + unit_sprite.h + (int)(UI_TEXT_SMALL_Y * scale_y), white, name);
        snprintf(buf, sizeof(buf), "Cout : %d", def->cost);
        render_text(renderer, lowerFont, zones.right.x + pad_x, unit_sprite.y + unit_sprite.h + (int)(UI_TEXT_COST_Y * scale_y), muted, buf);
        snprintf(buf, sizeof(buf), "PV %d  Atk %d  Def %d  PM %d", def->pv, def->atk, def->def, def->pm);
        render_text(renderer, lowerFont, zones.right.x + pad_x, unit_sprite.y + unit_sprite.h + (int)(UI_TEXT_STATS_Y * scale_y), muted, buf);
        render_text(renderer, lowerFont, zones.right.x + pad_x, unit_sprite.y + unit_sprite.h + (int)(UI_TEXT_DESC_Y * scale_y), muted, desc);
        if (cm->selected_unit != NULL) {
            render_text(renderer, lowerFont, zones.right.x + pad_x, unit_sprite.y + unit_sprite.h + (int)(UI_TEXT_WARN_Y * scale_y), muted, "Case occupee");
        } else if (type == GUERRIER && !city_has_caserne(cm->selected_city)) {
            render_text(renderer, lowerFont, zones.right.x + pad_x, unit_sprite.y + unit_sprite.h + (int)(UI_TEXT_WARN_Y * scale_y), muted, "Caserne requise");
        }
    } else {
        render_text(renderer, cm->font, cm->panel.x + (int)(scale_x), cm->panel.y + (int)(20 * scale_y), white, "Informations");

        if (cm->selected_city != NULL) {

            render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(50 * scale_y), white, "Ville :");

            snprintf(buf, sizeof(buf), "Population : %d", cm->selected_city->population);
            render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(70 * scale_y), white, buf);

            snprintf(buf, sizeof(buf), "Production : %d", cm->selected_city->production);
            render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(90 * scale_y), muted, buf);

            snprintf(buf, sizeof(buf), "Nourriture : %d", cm->selected_city->food_total);
            render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(110 * scale_y), muted, buf);

            // Batiments
            render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(130 * scale_y), white, "Batiments :");
            if (cm->selected_city->batiments) {
                char bat_buf[256] = "";
                int count = 0;

                if (cm->selected_city->batiments->caserne) { if (count == 0) strcpy(bat_buf, "Caserne"); count++; }
                if (cm->selected_city->batiments->grenier) { if (count == 0) strcpy(bat_buf, "Grenier"); count++; }
                if (cm->selected_city->batiments->atelier) { if (count == 0) strcpy(bat_buf, "Atelier"); count++; }
                if (cm->selected_city->batiments->biblioteque) { if (count == 0) strcpy(bat_buf, "Biblio"); count++; }
                if (cm->selected_city->batiments->marche) { if (count == 0) strcpy(bat_buf, "Marche"); count++; }
                if (cm->selected_city->batiments->muraille) { if (count == 0) strcpy(bat_buf, "Muraille"); count++; }

                if (count == 0) {
                    strcpy(bat_buf, "Aucun");
                } else if (count > 1) {
                    strcat(bat_buf, "...");
                }
                
                render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(150 * scale_y), muted, bat_buf);
            } else {
                render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(150 * scale_y), muted, "Aucun");
            }

            // Projet en cours
            render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(170 * scale_y), white, "Projet en cours :");
            if (cm->selected_city->projet) {
                const char* proj_name = "Inconnu";
                switch(cm->selected_city->projet->type) {
                    case Projet_Grenier: proj_name = "Grenier"; break;
                    case Projet_Atelier: proj_name = "Atelier"; break;
                    case Projet_Biblioteque: proj_name = "Biblio"; break;
                    case Projet_Marche: proj_name = "Marche"; break;
                    case Projet_Caserne: proj_name = "Caserne"; break;
                    case Projet_Muraille: proj_name = "Muraille"; break;
                    case Projet_Colon: proj_name = "Colon"; break;
                    case Projet_Guerrier: proj_name = "Guerrier"; break;
                }
                snprintf(buf, sizeof(buf), "%s (%d/%d)", proj_name, cm->selected_city->production, cm->selected_city->projet->cout);
                render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(190 * scale_y), muted, buf);
            } else {
                render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(190 * scale_y), muted, "Aucun");
            }

        } else {
            render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(50 * scale_y), white, "Aucune ville");
        }
    }

    for (int i = 0; i < cm->button_count; i++) { // Affiche les boutons du menu en bas
        int disabled = citymenu_button_disabled(cm, map, cm->buttons[i].action);
        render_button(renderer, cm->font, &cm->buttons[i], cm->selection == cm->buttons[i].action, disabled);
    }
    
}


int Citymenu_HandleEvent(SDL_Event* event, Citymenu* cm, Map* map, Game* game) {
    if (event == NULL || cm == NULL || cm->button_count <= 0) {
        return 0;
    }

    if (event->type != SDL_MOUSEBUTTONDOWN) {
        return 0;
    }

    SDL_Point point = {event->button.x, event->button.y}; // position du clic
    for (int i = 0; i < cm->button_count; i++) {
        if (SDL_PointInRect(&point, &cm->buttons[i].rect)) {
            if (citymenu_button_disabled(cm, map, cm->buttons[i].action)) {
                return 1;
            }
            citymenu_apply_action(cm, map, game, cm->buttons[i].action);
            return 1;
        }
    }

    // Si le clic est dans le panel mais pas sur un bouton, on le consomme quand même pour ne pas cliquer à travers le menu
    if (SDL_PointInRect(&point, &cm->panel)) {
        return 1;
    }

    return 0;
}
