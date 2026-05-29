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
#include "main.h"

void inputs(SDL_Event *event, Input *input, App *app, Camera *camera,
    int taille_case, int largeur, int hauteur, int *selectedx, int *selectedy,
    Map* map, Citymenu* citymenu, Game* game, MenuDem *menu, Etat *etat, Interface *interface, MenuPause *mp, int seed,MenuFin *mf) {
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
        verifier_conditions_fin(game);
        break;

        case (SDLK_F12):
        SDL_GetMouseState(&mousex, &mousey);
        printf("DEBUG UI - Position de la souris : X = %d, Y = %d\n", mousex, mousey);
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
                    printf("Echec du chargement de la sauvegarde (sorry :( )\n");
                }
            }
            return;
        }
        if (*etat == ETAT_JEU) {
            if (pointbutton(x,y,mp->b_save)==1) {
                save_game(game,map, "savegame.sav");
                return;
            }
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
    // If the city menu is visible, let it consume button clicks first.
    if (citymenu && citymenu->visible) {
        if (event->type == SDL_MOUSEBUTTONDOWN && Citymenu_HandleEvent(event, citymenu, map, game)) {
            return;
        }
        // Pas de second "return;" ici, ce qui permet de cliquer à côté du menu pour changer de case
    }

    int mx = event->button.x;
    int my = event->button.y;

    int mindist = -1;

    for (int row = 0; row < hauteur; row++) {
        for (int col = 0; col < largeur; col++) {

            int hexw = taille_case;
            int hexh = taille_case;

            int cy = row * hexw + (col % 2) * (hexw / 2) + hexw / 2 - camera->y;
            int cx = col * (hexh / 1.3) + (hexh / 1.5) - camera->x;

            int dx = mx - cx;
            int dy = my - cy;

            int dist = dx * dx + dy * dy;

            if (mindist == -1 || dist < mindist) {
                mindist = dist;
                *selectedx = col;
                *selectedy = row;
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
        }
    
    // Debug: print selection and whether there's a city
    if (*selectedy < 0 || *selectedy >= hauteur || *selectedx < 0 || *selectedx >= largeur) {
        //printf("Click world=(%d,%d) -> out of bounds selected=(%d,%d)\n", mx, my, *selectedy, *selectedx);
    } else {
        if (citymenu->state == CITYMENU_STATE_MOVE && citymenu->selected_unit != NULL) {
            
            Unit* u = citymenu->selected_unit;

            MoveUnitToDestination(game, map, u, *selectedx, *selectedy);
            printf("Ordre de deplacement envoye vers la case (%d, %d)\n", *selectedy, *selectedx);

            // Une fois le deplacement gere, on referme/reset le menu
            citymenu->visible = 0;
            Citymenu_SetState(citymenu, CITYMENU_STATE_MAIN);
        } else if (citymenu->state == CITYMENU_STATE_ATTACK && citymenu->selected_unit != NULL) {
            

            Unit* u = citymenu->selected_unit;
            // Verifier que la case de destination contient un ennemi
            if (map->cases[*selectedy][*selectedx].unit != NULL && map->cases[*selectedy][*selectedx].unit->ally == 0) {
               fightclub(u->x, u->y, *selectedx, *selectedy, map, game);
               printf("Attaque effectuee sur la case (%d, %d)\n", *selectedy, *selectedx);
            } else {
                printf("Attaque impossible sur (%d, %d)\n", *selectedy, *selectedx);
            }

            // Une fois l'attaque geree, on referme/reset le menu
            citymenu->visible = 0;
            Citymenu_SetState(citymenu, CITYMENU_STATE_MAIN);
        } else {
            // logique d'ouverture du menu: on affiche pour tout clic valide sur la carte
            citymenu->visible = 1;
            citymenu->selected_city = map->cases[*selectedy][*selectedx].ville;
            citymenu->selected_x = *selectedx;
            citymenu->selected_y = *selectedy;
            citymenu->selected_unit = NULL;
            if (map->cases[*selectedy][*selectedx].unit != NULL && map->cases[*selectedy][*selectedx].unit->ally == 1) {
                citymenu->selected_unit = map->cases[*selectedy][*selectedx].unit;
            }
            // On réinitialise l'état du menu sur "MAIN" quand on clique sur une tuile
            Citymenu_SetState(citymenu, CITYMENU_STATE_MAIN);
        }
    }
    }


    }
}
