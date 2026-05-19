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
#include "input.h"
#include "ui.h"

void inputs(SDL_Event *event, Input *input, App *app, Camera *camera,
    int taille_case, int largeur, int hauteur, int *selectedx, int *selectedy,
    Map* map, Citymenu* citymenu, Game* game) {

    (void)input; 
    (void)game;
    if (event->type == SDL_QUIT) {
        app->running =0;
    }
    if (event->type == SDL_KEYDOWN) {
        switch (event->key.keysym.sym) {
        case SDLK_UP: camera_move(camera,0,-20);
        break;
        case SDLK_DOWN: camera_move(camera,0,20);
        break;
        case SDLK_LEFT: camera_move(camera,-20,0);
        break;
        case SDLK_RIGHT: camera_move(camera,20,0);
        break;
        case (SDLK_KP_PLUS): 
        case (SDLK_EQUALS): camera_zoom(camera, 1.1);
        break;
        case (SDLK_UNDERSCORE):
        case (SDLK_KP_MINUS): camera_zoom(camera, 0.9);
    }
        
    }
    if (event->type == SDL_MOUSEBUTTONDOWN) {

    // If city menu is visible, do not change the map selection here.
    if (citymenu && citymenu->visible) {
        return;
    }

    int mx = event->button.x + camera->x;
    int my = event->button.y + camera->y;

    int mindist = -1;

    for (int i = 0; i < hauteur; i++) {
        for (int j = 0; j < largeur; j++) {

            int hexw = taille_case;
            int hexh = taille_case * 3 / 2;

            int cx = j * hexw + (i % 2) * (hexw / 2) + hexw / 2;
            int cy = i * (hexh / 1.92) + (hexh / 1.52);

            int dx = mx - cx;
            int dy = my - cy;

            int dist = dx * dx + dy * dy;

            if (mindist == -1 || dist < mindist) {
                mindist = dist;
                *selectedx = j;
                *selectedy = i;
            }
        }
    } 
    
    // Debug: print selection and whether there's a city
    if (*selectedy < 0 || *selectedy >= hauteur || *selectedx < 0 || *selectedx >= largeur) {
        printf("Click world=(%d,%d) -> out of bounds selected=(%d,%d)\n", mx, my, *selectedx, *selectedy);
    } else {
        int has_city = (map->cases[*selectedy][*selectedx].ville != NULL);
        int has_unit = (map->cases[*selectedy][*selectedx].unit != NULL);
        printf("Click window=(%d,%d) world=(%d,%d) selected=(%d,%d) has_city=%d has_unit=%d\n", event->button.x, event->button.y, mx, my, *selectedx, *selectedy, has_city, has_unit);

        // logique d'ouverture du menu de la tuile
        if (has_city || has_unit) {
            citymenu->visible = 1;
            citymenu->selected_city = map->cases[*selectedy][*selectedx].ville;
            citymenu->selected_unit = map->cases[*selectedy][*selectedx].unit;
        } else {
            citymenu->visible = 0;
            citymenu->selected_city = NULL;
            citymenu->selected_unit = NULL;
        }
    }

    }
}

