#ifndef UI_H
#define UI_H

#include <SDL2/SDL.h>
#include "initSDL.h"
#include "../map.h"
#include "camera.h"
#include "../game.h"

typedef struct Citymenu {
    int visible;

    Ville* selected_city;
    Unit* selected_unit;

    int selection;
    int list_selection;
    int focus;

} Citymenu;


#define BASE_WIDTH 1920.0f
#define BASE_HEIGHT 1080.0f

extern float ui_scale;
extern float ui_scale_x;
extern float ui_scale_y;

#define UI_X(v) ((int)((v) * ui_scale_x))
#define UI_Y(v) ((int)((v) * ui_scale_y))
#define UI(v)   ((int)((v) * ui_scale))

void update_ui_scale(SDL_Renderer* renderer);


int Citymenu_Init(Citymenu* cm, App* app);

void Citymenu_Destroy(Citymenu* cm);

int Citymenu_HandleEvent(
    SDL_Event* event,
    Citymenu* cm,
    Map* map,
    Game* game
);

void Citymenu_Render(
    App* app,
    Map* map,
    Camera* cam,
    Citymenu* cm,
    Game* game
);

#endif