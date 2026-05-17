#ifndef render_map_h
#define render_map_h

#include <SDL/SDL2.h>
#include "../map.h"
#include "../game.h"
#include "camera.h"
#include "initSDL.h"

void render_map(App* app, Map* map, Camera* cam, int selectedx, int selectedy);

#endif