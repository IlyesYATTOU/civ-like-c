#ifndef UI_H
#define UI_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "initSDL.h"
#include "camera.h"
#include "../map.h"
#include "../game.h"
#include "../building.h"

typedef enum {
    CITYMENU_ACTION_NONE,
    CITYMENU_ACTION_TRAIN_UNIT,
    CITYMENU_ACTION_TRAIN_PREV,
    CITYMENU_ACTION_TRAIN_NEXT,
    CITYMENU_ACTION_BUILD_PREV,
    CITYMENU_ACTION_BUILD_NEXT,
    CITYMENU_ACTION_BUILD_CREATE,
    CITYMENU_ACTION_BUILDING,
    CITYMENU_ACTION_UNITS,
    CITYMENU_ACTION_MOVE_UNIT,
    CITYMENU_ACTION_ATTACK_UNIT,
    CITYMENU_ACTION_COLONIZE,
    CITYMENU_ACTION_BACK,
    CITYMENU_ACTION_CLOSE
} CitymenuAction;


typedef enum {
    OVERLAY_NONE,
    OVERLAY_MOVE,
    OVERLAY_ATTACK
} OverlayMode;



typedef enum {
    CITYMENU_STATE_MAIN,
    CITYMENU_STATE_UNITS,
    CITYMENU_STATE_BUILDING,
    CITYMENU_STATE_MOVE,
    CITYMENU_STATE_ATTACK
} CitymenuState;

typedef struct CitymenuButton {
    SDL_Rect rect;
    const char *label;
    CitymenuAction action;
} CitymenuButton;

#define CITYMENU_MAX_BUTTONS 8

typedef struct Citymenu {
    int visible;
    CitymenuState state;
    Ville *selected_city;
    Unit *selected_unit;
    int selected_x;
    int selected_y;
    UnitType train_unit_type;
    BuildingType build_type;
    CitymenuAction selection;
    SDL_Rect panel;
    TTF_Font *font;
    TTF_Font *detail_font;
    CitymenuButton buttons[CITYMENU_MAX_BUTTONS];
    int button_count;
    SDL_Texture* background;
    SDL_Texture* main_sprite;
} Citymenu;

int Citymenu_Init(Citymenu *cm, App *app);

void Citymenu_Destroy(Citymenu *cm);

void Citymenu_AddButton(Citymenu *cm, const char *label, CitymenuAction action);

void Citymenu_SetState(Citymenu* cm, CitymenuState state);

int Citymenu_HandleEvent(
    SDL_Event *event,
    Citymenu *cm,
    Map *map,
    Game *game
);

void Citymenu_Render(
    App *app,
    Map *map,
    Camera *cam,
    Citymenu *cm,
    Game *game
);

#endif