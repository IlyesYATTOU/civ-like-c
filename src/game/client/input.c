#include <ncurses.h>
#include "input.h"
#include "../map.h"
#include "render/camera.h"
#include "render.h"
#include "gamestate.h"
#include "../deplacement.h"
#include "../technologies.h"
#include "../game.h"
#include <string.h>

int handle_input(int ch, int *CurseurX, int *CurseurY, Map* map, Game* game) {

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
            case 't':
            case 'T':
                currentState = STATE_TECH;
                break;

            case '\n':
            case KEY_ENTER:
            
                if (map->cases[*CurseurY][*CurseurX].unit != NULL) {
                    currentState = STATE_UNIT_MENU;
                    UnitMenuSelection = 0;
                    selectedUnitX = *CurseurX;
                    selectedUnitY = *CurseurY;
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
            
            case ' ':
            case 'n':
            case 'N':
                game_next_turn(game);
                SetBottomMessage("Tour suivant !", 20);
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

    case STATE_MOVE: {
        if (selectedUnitX == -1 || selectedUnitY == -1 || map->cases[selectedUnitY][selectedUnitX].unit == NULL) {
            currentState = STATE_MAP;
            break;
        }
        
        Unit* selectedUnit = map->cases[selectedUnitY][selectedUnitX].unit;
        int startX = selectedUnit->x;
        int startY = selectedUnit->y;
        
        switch (ch) {

            case KEY_LEFT:
                if (*CurseurX > 0) (*CurseurX)--;
                DrawMoveOverlay(startX, startY, *CurseurX, *CurseurY, map);
                break;

            case KEY_RIGHT:
                if (*CurseurX < Largeur - 1) (*CurseurX)++;
                DrawMoveOverlay(startX, startY, *CurseurX, *CurseurY, map);
                break;

            case KEY_UP:
                if (*CurseurY > 0) (*CurseurY)--;
                DrawMoveOverlay(startX, startY, *CurseurX, *CurseurY, map);
                break;

            case KEY_DOWN:
                if (*CurseurY < Hauteur - 1) (*CurseurY)++;
                DrawMoveOverlay(startX, startY, *CurseurX, *CurseurY, map);
                break;

            case '\n':
            case '\r':
            case KEY_ENTER:
                if (DeplacementValide(map, startX, startY, *CurseurX, *CurseurY)) {
                    CaseAccessible list[Hauteur * Largeur];
                    int nb = GetAccessibleCases(map, startX, startY, selectedUnit->move_points, list);
                    int valid = 0;
                    int pmRestants = 0;

                    for (int i = 0; i < nb; i++) {
                        if (list[i].x == *CurseurX && list[i].y == *CurseurY) {
                            valid = 1;
                            pmRestants = list[i].pmRestant;
                            break;
                        }
                    }

                    if (valid || (startX == *CurseurX && startY == *CurseurY)) {
                        map->cases[selectedUnitY][selectedUnitX].unit = NULL;
                        selectedUnit->x = *CurseurX;
                        selectedUnit->y = *CurseurY;
                        selectedUnit->move_points = pmRestants;
                        map->cases[*CurseurY][*CurseurX].unit = selectedUnit;
                        
                        selectedUnitX = -1;
                        selectedUnitY = -1;
                        currentState = STATE_MAP;
                    }
                }
                break;

            case 27:
                currentState = STATE_UNIT_MENU;
                *CurseurX = selectedUnitX;
                *CurseurY = selectedUnitY;
                break;
        }
        break;
    }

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
        
    case STATE_TECH: { // Gestion de la navigation dans le menu des technologies
        static int current_node_idx = 1; // On commence à 1 pour éviter de sélectionner la technologie racine qui n'est pas censée être sélectionnable
        if (NodeCount > 1 && (current_tech == nodes[0].tech || current_tech == NULL)) {
            current_tech = nodes[current_node_idx].tech;
            TechNode* node = FindNode(current_tech);
            if (node != NULL) {
                CameraCenterTech(node->depth * 32 + 2, node->posY * 6 + 2); 
            }
        }     
        switch (ch) {

            case KEY_LEFT:
            case KEY_UP:
                if (NodeCount > 1) { //on centre sur la techno précédente
                    current_node_idx--;
                    if (current_node_idx < 1) current_node_idx = NodeCount - 1;
                    current_tech = nodes[current_node_idx].tech;
                    TechNode* node = FindNode(current_tech);
                    if (node != NULL) {
                        CameraCenterTech(node->depth * 32 + 2, node->posY * 6 + 2);
                    }
                }
                break;

            case KEY_RIGHT:
            case KEY_DOWN:
                if (NodeCount > 1) {  //on centre sur la techno suivante 
                    current_node_idx++;
                    if (current_node_idx >= NodeCount) current_node_idx = 1;
                    current_tech = nodes[current_node_idx].tech;
                    TechNode* node = FindNode(current_tech);
                    if (node != NULL) {
                        CameraCenterTech(node->depth * 32 + 2, node->posY * 6 + 2);
                    }
                }
                break;

            case '\n':
            case '\r':
            case KEY_ENTER:
                if (current_tech != NULL) {
                if (ConfirmMenu(tech_tree, "Voulez-vous debloquer cette technologie ?")) {

                    werase(bottom_ui);
                    box(bottom_ui, 0, 0);

                    if (current_tech == NULL) {
                        mvwprintw(bottom_ui, 1, 2, "[DEBUG] current_tech = NULL");
                    } else {
                        mvwprintw(bottom_ui, 1, 2, "[DEBUG] Tech: %s", current_tech->name);
                        mvwprintw(bottom_ui, 2, 2, "Cost: %d | Sci: %d", current_tech->cost, sci);
                        mvwprintw(bottom_ui, 3, 2, "Status: %d (0=done,1=ok,>1=locked)", current_tech->status);

                        if (current_tech->status > 1) {
                            mvwprintw(bottom_ui, 4, 2, "-> BLOQUEE (prerequis manquants)");
                        } 
                        else if (current_tech->status == 0) {
                            mvwprintw(bottom_ui, 4, 2, "-> DEJA DEBLOQUEE");
                        } 
                        else if (current_tech->cost > sci) {
                            mvwprintw(bottom_ui, 4, 2, "-> PAS ASSEZ DE SCIENCE");
                        } 
                        else {
                            mvwprintw(bottom_ui, 4, 2, "-> OK DEBLOQUABLE");
                        }

                        // tentative d'unlock
                        if (current_tech->status == 1 && current_tech->cost <= sci) {
                            unlock_tech(current_tech);
                            mvwprintw(bottom_ui, 6, 2, "[DEBUG] UNLOCK EFFECTUE");
                        } else {
                            mvwprintw(bottom_ui, 6, 2, "[DEBUG] UNLOCK REFUSE");
                        }

                        mvwprintw(bottom_ui, 7, 2, "ptr: %p", current_tech);
                    }

                    wrefresh(bottom_ui);

                    wgetch(bottom_ui); // 🔥 pause pour voir le debug
                }
                break;
                }
            case 27: // Echap
                currentState = STATE_MAP;
                break;
        }
        
        if (current_tech != NULL) { // Si la technologie courante est valide, on s'assure que l'index du noeud courant est correct (utile si la technologie a été débloquée et que le pointeur a changé)
            for (int i = 1; i < NodeCount; i++) {
                if (nodes[i].tech == current_tech) {
                    current_node_idx = i;
                    break;
                }
            }
        }
        break;
    }
    }
    
    if (currentState != STATE_TECH) { 
    CameraSuivi(*CurseurX, *CurseurY); // On recentre la caméra sur le curseur après chaque mouvement, sauf si on est dans le menu des technologies où la caméra est centrée sur la technologie sélectionnée
    }

    return 0;
}
