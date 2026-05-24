#ifndef RENDER_MAP_H
#define RENDER_MAP_H

#include <SDL2/SDL.h>

#include "../map.h"
#include "../game.h"
#include "camera.h"
#include "initSDL.h"

void render_map(App* app, Map* map, Camera* cam, int selectedx, int selectedy);

#endif