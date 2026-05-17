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

void inputs(SDL_Event *event, Input *input, App *app, Camera *camera, int taille_case, int largeur, int hauteur, int *selectedx, int *selectedy) {

    (void)input; 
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
        int mindist=-1;
        *selectedx = (event->button.x+camera->x)/taille_case;
        *selectedy = (event->button.y +camera->y)/(taille_case*3/2);
        for (int i=0;i<hauteur;i++) {
            for (int j =0;j<largeur;j++) {
                int hexw = taille_case;
                int hexh= taille_case*3/2;
                int cx =j*hexw+(i%2)*(hexw/2)+hexw/2;
                int cy=i*(hexh/1.92)+(hexh/1.5);
                int dx = event->button.x+camera->x-cx;
                int dy = event->button.y +camera->y-cy;
                int dist = dx*dx+dy*dy;
                if (mindist==-1||dist<mindist) {
                    mindist=dist;
                    *selectedx=j;
                    *selectedy=i;
                }
            }
        }
    }
}
