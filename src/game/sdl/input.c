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
#include "main_menu.h"
#include "main.h"
#include "interface_map.h"

void inputs(SDL_Event *event, Input *input, App *app, Camera *camera,
    int taille_case, int largeur, int hauteur, int *selectedx, int *selectedy,
    Map* map, Citymenu* citymenu, Game* game, MenuDem *menu, Etat *etat, Interface *interface) {
    (void)input; 
    (void)game;
    if (event->type == SDL_QUIT) {
        app->running =0;
    }
    if (event->type == SDL_KEYDOWN) {
        int mousex;
        int mousey;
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

        SDL_GetMouseState(&mousex,&mousey);
        camera_zoom(camera, 1.1, mousex, mousey);
        
        break;

        case (SDLK_p):

        SDL_GetMouseState(&mousex,&mousey);
        camera_zoom(camera, 1.1, mousex, mousey);

        break;

        case (SDLK_m):

        SDL_GetMouseState(&mousex,&mousey);
        camera_zoom(camera, 0.9, mousex, mousey);
        break;

        case (SDLK_KP_MINUS):

        SDL_GetMouseState(&mousex,&mousey);
        camera_zoom(camera, 0.9, mousex, mousey);
        break;

        case (SDLK_n):
        game_next_turn(game,map);
    }
        
    }
    if (event->type == SDL_MOUSEBUTTONDOWN) {
        int x = event->button.x;
        int y = event->button.y;
        if (*etat == ETAT_MENU) {
            if (pointbutton(x,y,menu->b_quit)==1) {
                app->running =0;
            }
            if (pointbutton(x,y,menu->b_newgame)==1) {
                *etat = ETAT_JEU;
            }
            return;
        }
        if (*etat == ETAT_JEU) {
            if (pointbutton(x,y,interface->b_tour)==1) {
                game_next_turn(game,map);
            }
        }

    // If the city menu is visible, let it consume button clicks first.
    if (citymenu && citymenu->visible) {
        if (event->type == SDL_MOUSEBUTTONDOWN && Citymenu_HandleEvent(event, citymenu, map, game)) {
            return;
        }
        return;
    }

    int mx = event->button.x;
    int my = event->button.y;

    int mindist = -1;

    for (int i = 0; i < hauteur; i++) {
        for (int j = 0; j < largeur; j++) {

            int hexw = taille_case;
            int hexh = taille_case;

            int cy = j * hexw + (i% 2) * (hexw / 2) + hexw / 2 -camera->y;
            int cx = i * (hexh / 1.3) + (hexh / 1.5)-camera->x;

            int dx = mx - cx;
            int dy = my - cy;

            int dist = dx * dx + dy * dy;

            if (mindist == -1 || dist < mindist) {
                mindist = dist;
                *selectedx = i;
                *selectedy = j;
            }
        }
    } 
    
    // Debug: print selection and whether there's a city
    if (*selectedy < 0 || *selectedy >= hauteur || *selectedx < 0 || *selectedx >= largeur) {
        //printf("Click world=(%d,%d) -> out of bounds selected=(%d,%d)\n", mx, my, *selectedy, *selectedx);
    } else {
        int has_city = (map->cases[*selectedy][*selectedx].ville != NULL);
        //printf("Click window=(%d,%d) world=(%d,%d) selected=(%d,%d) has_city=%d\n", event->button.x, event->button.y, mx, my, *selectedy, *selectedx, has_city);

        // logique d'ouverture du menu de la ville
        if (has_city) {
            citymenu->visible = 1;
            citymenu->selected_city = map->cases[*selectedy][*selectedx].ville;
        } else {
            citymenu->visible = 0;
            citymenu->selected_city = NULL;
        }
    }

    }
}

