#ifndef INPUT_H
#define INPUT_H

#include <SDL2/SDL.h>

#include "../game.h"
#include "../map.h"
#include "camera.h"

typedef struct {

    int mouse_x;
    int mouse_y;

} InputState;

void handle_input(SDL_Event* event,
                  InputState* input,
                  Game* game,
                  Map* map,
                  Camera* camera,
                  int* selectedx,
                  int* selectedy,
                  int largeur,
                  int hauteur,
                  int taille_case);

#endif