#include "../map.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <math.h>
#include "../map.h"
#include "../game.h"
#include "../cities.h"
#include "../unit.h"
#include "initSDL.h"
#include "camera.h"

typedef struct input {
    int mouse_x;
    int mouse_y;
} Input;

void inputs(SDL_Event *event, Input *input, App *app, Camera *camera, int taille_case, int largeur, int hauteur);
