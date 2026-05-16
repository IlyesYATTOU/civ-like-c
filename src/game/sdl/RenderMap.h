#ifndef RENDERMAP_H
#define RENDERMAP_H

#include <SDL2/SDL.h>

#include "../map.h"
#include "../game.h"
#include "camera.h"
#include "initSDL.h"

void render_map(App* app,
                Map* map,
                Camera* camera,
                int selectedx,
                int selectedy,
                int largeur,
                int hauteur,
                int taille_case);

#endif