#ifndef UI_H
#define UI_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "initSDL.h"
#include "camera.h"
#include "../map.h"
#include "../game.h"

typedef enum {
    CITYMENU_ACTION_NONE,
    CITYMENU_ACTION_TRAIN_UNIT,
    CITYMENU_ACTION_BUILDING,
    CITYMENU_ACTION_CLOSE
} CitymenuAction;

typedef struct CitymenuButton {
    SDL_Rect rect;
    const char *label;
    CitymenuAction action;
} CitymenuButton;

#define CITYMENU_MAX_BUTTONS 8

typedef struct Citymenu {
    int visible;
    Ville *selected_city;
    CitymenuAction selection;
    SDL_Rect panel;
    TTF_Font *font;
    CitymenuButton buttons[CITYMENU_MAX_BUTTONS];
    int button_count;
    SDL_Texture* background;
} Citymenu;

int Citymenu_Init(Citymenu *cm, App *app);

void Citymenu_Destroy(Citymenu *cm);

void Citymenu_AddButton(Citymenu *cm, const char *label, CitymenuAction action);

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