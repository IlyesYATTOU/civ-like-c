#ifndef INPUT_H
#define INPUT_H

#include <SDL2/SDL.h>
#include "main.h"
#include "initSDL.h"
#include "camera.h"
#include "../map.h"
#include "ui.h"
#include "../game.h"
#include "main_menu.h"
#include "interface_map.h"
#include "../sauvegarde.h"

typedef struct input {
    int mouse_x;
    int mouse_y;
} Input;

void inputs(SDL_Event *event, Input *input, App *app, Camera *camera, int taille_case, int largeur, int hauteur, int *selectedx, int *selectedy, Map* map, Citymenu* citymenu, Game* game, MenuDem *menu, Etat *etat, Interface *interface, MenuPause *mp, int seed,MenuFin *mf);

#endif
