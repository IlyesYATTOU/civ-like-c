#include <ncurses.h>
#include "input.h"
#include "../map.h"
#include "render/camera.h"
#include "render.h"




int handle_input(int ch, int *CurseurX, int *CurseurY) { //Handlei input du clavier pour déplacer le curseur et faire suivre la caméra 
    switch (ch) {
        case KEY_LEFT: // Si la touche flèche gauche est pressée et que le niveau de détail est à 0, déplacer le curseur vers la gauche.
            if (DetailUnit == 1) { // Si le niveau de détail est à 1, le remettre à 0 pour cacher les détails de l'unité.
                DetailUnit = 0;
                break;
            }
            if (*CurseurX > 0) (*CurseurX)--; // Déplace le curseur vers la gauche, en s'assurant de ne pas sortir des limites de la carte 
            // cette facon d'ecrire un if permet de faire une action sur une variable sans avoir besoin d'accolades pour un bloc de code, ce qui rend le code plus concis et lisible pour des actions simples comme celle-ci.
            break;
        case KEY_RIGHT: // Si la touche flèche droite est pressée et que le niveau de détail est à 0, déplacer le curseur vers la droite.
            if (DetailUnit == 1) { // Si le niveau de détail est à 1, le remettre à 0 pour cacher les détails de l'unité.
                DetailUnit = 0;
                break;
            }
                if (*CurseurX < Largeur - 1) (*CurseurX)++;
            break;
        case KEY_UP: // Si la touche flèche haut est pressée et que le niveau de détail est à 0, déplacer le curseur vers le haut.
            if (DetailUnit == 1) { // Si le niveau de détail est à 1, le remettre à 0 pour cacher les détails de l'unité.
                DetailUnit = 0;
                break;
            }
            if (*CurseurY > 0) (*CurseurY)--;
            break;

        case KEY_DOWN: // Si la touche flèche bas est pressée et que le niveau de détail est à 0, déplacer le curseur vers le bas.
            if (DetailUnit == 1) { // Si le niveau de détail est à 1, le remettre à 0 pour cacher les détails de l'unité.
                DetailUnit = 0;
                break;
            }
            if (*CurseurY < Hauteur - 1) (*CurseurY)++;
            break;
        case '\r':
        case KEY_ENTER:
        case '\n': // Touche Entrée
            CameraCenter(*CurseurX, *CurseurY); // Centre la caméra sur la position du curseur lorsque l'utilisateur appuie sur la touche Entrée.
            if (DetailUnit == 1) {
                DetailUnit = 0; // Si le niveau de détail est à 1, le remettre à 0 pour cacher les détails de l'unité.
            } else {
                DetailUnit = 1; // Si le niveau de détail est à 0, le mettre à 1 pour afficher les détails de l'unité.
            }
            break;
        
        case '+':
        case '=':
            AdjustHexZoom(1);

            CameraCenter(*CurseurX, *CurseurY);
            break;
        case '-':
        case '_':
            AdjustHexZoom(-1);
            CameraCenter(*CurseurX, *CurseurY);
            break;
        case 'q':
        case 'Q':
            return 1;
            
        case KEY_MOUSE : { // Si un événement de souris est détecté et que le niveau de détail est à 0, traiter l'événement de clic pour déplacer le curseur à la position cliquée sur la carte.
            MEVENT event;
            if (DetailUnit == 1) { // Si le niveau de détail est à 1, le remettre à 0 pour cacher les détails de l'unité.
                DetailUnit = 0;
                break;
            }
            if (getmouse(&event) == OK) {
                if (event.bstate & (BUTTON1_CLICKED | BUTTON1_PRESSED)) {
                    int screen_x = event.x;
                    int screen_y = event.y - UI_HEIGHT;
                    
                    if (screen_y >= 0 && screen_x >= 0) {
                        int map_y = camera_y + (screen_y / HEX_ROW_STEP); //y reel 
                        
                        int offset = (map_y % 2 != 0) ? (HEX_COL_STEP / 2) : 0; // Les lignes impaires ont un décalage horizontal (obvious mais)
                        

                        int dx = screen_x - offset;
                        int map_x = camera_x;
                        if (dx >= 0) {
                            map_x += dx / HEX_COL_STEP;
                        } else {
                            map_x += (dx - HEX_COL_STEP + 1) / HEX_COL_STEP; // Gère proprement la division si dx est négatif
                        }
                        
                        if (map_x >= 0 && map_x < Largeur && map_y >= 0 && map_y < Hauteur) {
                            *CurseurX = map_x;
                            *CurseurY = map_y;
                        }
                    }
                }
            }
            break;
        }
    }

    CameraSuivi(*CurseurX, *CurseurY);
    return 0;
}
