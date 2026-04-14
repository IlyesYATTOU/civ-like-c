#include <ncurses.h>
#include "input.h"
#include "../map.h"
#include "render/camera.h"
#include "render.h"
#include "gamestate.h"

int handle_input(int ch, int *CurseurX, int *CurseurY, Map* map) {

    switch (currentState) {

    case STATE_MAP:
        switch (ch) {

            case KEY_LEFT:
                if (*CurseurX > 0) (*CurseurX)--;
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

            case '\n':
            case KEY_ENTER:
            
                if (map->cases[*CurseurY][*CurseurX].unit != NULL) {
                    currentState = STATE_UNIT_MENU;
                    UnitMenuSelection = 0;
                    AdjustHexZoom(1); 
                    CameraCenter(*CurseurX, *CurseurY);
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
        }
        break;

    case STATE_UNIT_MENU:
        switch (ch) {

            case KEY_UP:
                UnitMenuSelection--;
                if (UnitMenuSelection < 0) UnitMenuSelection = 0;
                break;

            case KEY_DOWN:
                UnitMenuSelection++;
                if (UnitMenuSelection > 1) UnitMenuSelection = 1;
                break;

            case 27:
                currentState = STATE_MAP;
                break;

            case '\n':
            case KEY_ENTER:
                if (UnitMenuSelection == 0) currentState = STATE_MOVE;
                if (UnitMenuSelection == 1) currentState = STATE_ATTACK;
                break;
        }
        break;

    case STATE_MOVE:
        switch (ch) {

            case KEY_LEFT:
                if (*CurseurX > 0) (*CurseurX)--;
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

            case '\n':
            case KEY_ENTER:
                currentState = STATE_MAP;
                break;

            case 27:
                currentState = STATE_UNIT_MENU;
                break;
        }
        break;

    case STATE_ATTACK:
        switch (ch) {

            case KEY_LEFT:
                if (*CurseurX > 0) (*CurseurX)--;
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

            case '\n':
            case KEY_ENTER:
                currentState = STATE_MAP;
                break;

            case 27:
                currentState = STATE_UNIT_MENU;
                break;
        }
        break;
    }

    CameraSuivi(*CurseurX, *CurseurY);
    return 0;
}