#include <ncurses.h>
#include "input.h"
#include "../map.h"
#include "camera.h"
#include "render.h"




int handle_input(int ch, int *CurseurX, int *CurseurY) { //Handlei input du clavier pour déplacer le curseur et faire suivre la caméra 
    switch (ch) {
        case KEY_LEFT:
            if (*CurseurX > 0) (*CurseurX)--; // Déplace le curseur vers la gauche, en s'assurant de ne pas sortir des limites de la carte 
            // cette facon d'ecrire un if permet de faire une action sur une variable sans avoir besoin d'accolades pour un bloc de code, ce qui rend le code plus concis et lisible pour des actions simples comme celle-ci.
            break;
        case KEY_RIGHT:
            if (*CurseurX < Largeur - 1) (*CurseurX)++;
            break;
        case KEY_UP:
            if (*CurseurY > 0) (*CurseurY)--;
            break;
        case KEY_DOWN:
            if (*CurseurY < Hauteur - 1) (*CurseurY)++;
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
    }

    CameraSuivi(*CurseurX, *CurseurY);
    return 0;
}