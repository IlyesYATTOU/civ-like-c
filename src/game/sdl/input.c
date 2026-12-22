#include "../map.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <math.h>
#include "../game.h"
#include "../cities.h"
#include "../unit.h"
#include "../deplacement.h"
#include "../barbares.h"
#include "input.h"
#include "ui.h"
#include "main_menu.h"
#include "main.h"
#include "interface_map.h"
#include "../sauvegarde.h"
#include "conditions_fin.h"

// Choisit la case dont le centre est le plus proche du clic (même disposition que render_map)
static void select_nearest_tile(int mx, int my, const Camera *camera, int taille_case, int largeur, int hauteur, int *selectedx, int *selectedy) {
    int mindist = -1;

    for (int row = 0; row < hauteur; row++) {
        for (int col = 0; col < largeur; col++) {
            int cx = col * (taille_case / 1.3) + (taille_case / 1.5) - camera->x;
            int cy = row * taille_case + (col % 2) * (taille_case / 2) + taille_case / 2 - camera->y;
            int dx = mx - cx;
            int dy = my - cy;
            int dist = dx * dx + dy * dy;

            if (mindist == -1 || dist < mindist) {
                mindist = dist;
                *selectedx = col;
                *selectedy = row;
            }
        }
    }
}

void inputs(SDL_Event *event, Input *input, App *app, Camera *camera,
    int taille_case, int largeur, int hauteur, int *selectedx, int *selectedy,
    Map* map, Citymenu* citymenu, Game* game, MenuDem *menu, Etat *etat, Interface *interface, MenuPause *mp, int seed,MenuFin *mf) {
    (void)input;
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
        verifier_conditions_fin(game);
        break;

        case (SDLK_ESCAPE):
        if (*etat ==ETAT_JEU) {
            *etat = ETAT_PAUSE;
        }
        else if (*etat == ETAT_PAUSE) {
            *etat = ETAT_JEU;
        }
    }

    }
    if (event->type == SDL_MOUSEBUTTONDOWN) {
        int x = event->button.x;
        int y = event->button.y;

        if (*etat==ETAT_FIN) {
            if (pointbutton(x,y, mf->b_menu)==1) {
                game->status=0;
                *etat = ETAT_MENU;
            }
            return;
        }
        if (*etat == ETAT_PAUSE) {
            if (pointbutton(x,y,mp->b_resume)==1) {
                *etat = ETAT_JEU;
                return;
            }
            if (pointbutton(x,y,mp->b_save)==1) {
                save_game(game, map, "savegame.sav");
                return;
            }
            if (pointbutton(x,y,mp->b_quit)==1) {
                *etat = ETAT_MENU;
                return;
            }
            return;
        }
        if (*etat == ETAT_MENU) {
            if (pointbutton(x,y,menu->b_quit)==1) {
                app->running =0;
            }
            if (pointbutton(x,y,menu->b_newgame)==1) {
                new_game(game, map, hauteur,largeur, seed,citymenu,app);
                *etat = ETAT_JEU;
                return;
            }
            if (pointbutton(x,y,menu->b_load)==1) {
                if (load_game(game,map, "savegame.sav")) {
                    *etat=ETAT_JEU;
                }
                else {
                    printf("Echec du chargement de la sauvegarde\n");
                }
            }
            return;
        }
        if (*etat == ETAT_JEU) {
            if (pointbutton(x,y,interface->b_tour)==1) {
                game_next_turn(game,map);
                verifier_conditions_fin(game);
                return;
            }
            if (pointbutton(x,y,interface->b_arbretech)==1) {
                interface->arbre_visible=!interface->arbre_visible;
                return;
            }
            if (interface->arbre_visible) {
                if(interface->selected!=NULL && pointbutton(x,y,interface->bouton_debloquer)==1) {
                    unlock_tech(interface->selected->tech,game);
                    return;
                }
                for (int i=0; i<NodeCount;i++) {
                    TechNode* n = &nodes[i];
                    if (TechIsRootNode(n)) {
                        continue;
                    }
                    int w,h;
                    SDL_GetWindowSize(app->window,&w,&h);
                    int bx = n->depth*TECH_SPACING_X-interface->camx+w/20;
                    int by = n->posY*TECH_SPACING_Y-interface->camy+h/10;
                    SDL_Rect box = {bx,by,TECH_BOX_W,TECH_BOX_H};
                    if (pointbutton(x,y,box)==1) {
                        interface->selected=n;
                        return;
                    }
                }
                return;
            }
        }

        // Le menu de ville traite d'abord les clics sur ses boutons ; un clic à côté change de case
        if (citymenu->visible && Citymenu_HandleEvent(event, citymenu, map, game)) {
            return;
        }

        select_nearest_tile(x, y, camera, taille_case, largeur, hauteur, selectedx, selectedy);
        Unit* target = map->cases[*selectedy][*selectedx].unit;

        if (citymenu->state == CITYMENU_STATE_MOVE && citymenu->selected_unit != NULL) {
            MoveUnitToDestination(game, map, citymenu->selected_unit, *selectedx, *selectedy);
            citymenu->visible = 0;
            Citymenu_SetState(citymenu, CITYMENU_STATE_MAIN);
        } else if (citymenu->state == CITYMENU_STATE_ATTACK && citymenu->selected_unit != NULL) {
            Unit* attacker = citymenu->selected_unit;
            if (target != NULL && target->ally == 0) {
                fightclub(attacker->x, attacker->y, *selectedx, *selectedy, map, game);
            }
            citymenu->visible = 0;
            Citymenu_SetState(citymenu, CITYMENU_STATE_MAIN);
        } else {
            // Un clic sur la carte ouvre le menu de la case choisie
            citymenu->visible = 1;
            citymenu->selected_city = map->cases[*selectedy][*selectedx].ville;
            citymenu->selected_x = *selectedx;
            citymenu->selected_y = *selectedy;
            citymenu->selected_unit = (target != NULL && target->ally == 1) ? target : NULL;
            Citymenu_SetState(citymenu, CITYMENU_STATE_MAIN);
        }
    }
}
