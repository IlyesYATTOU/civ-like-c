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
#include "render/deplacement.h"
#include "render/adminmode.h"

int handle_input(int ch, int *CurseurX, int *CurseurY, Map* map, Game* game) {

    if (ch == ' ' || ch == 'n' || ch == 'N') {
        game_next_turn(game, map);
        SetBottomMessage("Nouveau tour : ressources collectees | PMs restaures", 30);
    }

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

            case 'a':
            case 'A':
                AdminModeToggle();
                SetBottomMessage(AdminModeIsEnabled() ? "Admin: ON" : "Admin: OFF", 30);
                break;

            case 'g':
            case 'G':
                if (AdminModeIsEnabled()) {
                    AdminModeGiveGold(game, 100);
                    SetBottomMessage("Admin: +100 or", 20);
                }
                break;

            case 's':
            case 'S':
                if (AdminModeIsEnabled()) {
                    AdminModeGiveScience(game, 100);
                    SetBottomMessage("Admin: +100 science", 20);
                }
                break;

            case '0':
                if (AdminModeIsEnabled()) {
                char buf[32];
                int x, y;

                echo();
                curs_set(1);

                mvprintw(LINES - 2, 0, "Teleport X Y : ");
                getnstr(buf, sizeof(buf) - 1);

                sscanf(buf, "%d %d", &x, &y);

                noecho();
                curs_set(0);
                    AdminModeTeleport(x, y);
                    SetBottomMessage("Admin: Teleportation", 20);
                }
                break;
            case 'i':
            case 'I':
                if (AdminModeIsEnabled()) {
                    AdminModeInspectTile(map, game, *CurseurX, *CurseurY);
                }
                break;

            case '\n':
            case KEY_ENTER:
            
                if (map->cases[*CurseurY][*CurseurX].unit != NULL || map->cases[*CurseurY][*CurseurX].ville != NULL) {
                    currentState = STATE_UNIT_MENU;
                    UnitMenuSelection = 0;
                    selectedUnitX = *CurseurX;
                    selectedUnitY = *CurseurY;
                    
                    while (HEX_W <= 4) {
                        AdjustHexZoom(1);
                    }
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

            case 'V':
            case 'v':
                if (map->cases[*CurseurY][*CurseurX].ville != NULL) {
                    currentState = STATE_CITY_MENU;
                    selectedCityX = *CurseurX;
                    selectedCityY = *CurseurY;
                    if (HEX_W <= 4) {
                        AdjustHexZoom(1);
                    }
                    CameraCenter(*CurseurX, *CurseurY);
                }
                break;
        }
        break;

    case STATE_CITY_MENU:
        switch (ch) {
            
            case 27:
                currentState = STATE_MAP;
                selectedCityX = -1;
                selectedCityY = -1;
                break;

            case 'v':
            case 'V':
                if (map->cases[*CurseurY][*CurseurX].ville != NULL) {
                    selectedCityX = *CurseurX;
                    selectedCityY = *CurseurY;
                    while (HEX_W <= 4) {
                        AdjustHexZoom(1);
                    }
                    CameraCenter(*CurseurX, *CurseurY);
                }
                break;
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
        
        CaseAccessible list[Hauteur * Largeur];
        int nb_accessibles = GetAccessibleCases(map, startX, startY, selectedUnit->pm, list);
        HighlightAccessibleCases(map, startX, startY, selectedUnit->pm);
        switch (ch) {

            case KEY_LEFT:
                if (*CurseurX > 0) {
                    int nextX = *CurseurX - 1;
                    int nextY = *CurseurY;
                    int allow = 0;
                    for (int i=0; i<nb_accessibles; i++) { if(list[i].x == nextX && list[i].y == nextY) allow = 1;}
                    if(!allow && (nextX == startX && nextY == startY)) allow = 1;
                    if(allow) (*CurseurX)--;
                }
                DrawMoveOverlay(startX, startY, *CurseurX, *CurseurY, map);
                break;

            case KEY_RIGHT:
                if (*CurseurX < Largeur - 1) {
                    int nextX = *CurseurX + 1;
                    int nextY = *CurseurY;
                    int allow = 0;
                    for (int i=0; i<nb_accessibles; i++) { if(list[i].x == nextX && list[i].y == nextY) allow = 1;}
                    if(!allow && (nextX == startX && nextY == startY)) allow = 1;
                    if(allow) (*CurseurX)++;
                }
                DrawMoveOverlay(startX, startY, *CurseurX, *CurseurY, map);
                break;

            case KEY_UP:
                if (*CurseurY > 0) {
                    int nextX = *CurseurX;
                    int nextY = *CurseurY - 1;
                    int allow = 0;
                    for (int i=0; i<nb_accessibles; i++) { if(list[i].x == nextX && list[i].y == nextY) allow = 1;}
                    if(!allow && (nextX == startX && nextY == startY)) allow = 1;
                    if(allow) (*CurseurY)--;
                }
                DrawMoveOverlay(startX, startY, *CurseurX, *CurseurY, map);
                break;

            case KEY_DOWN:
                if (*CurseurY < Hauteur - 1) {
                    int nextX = *CurseurX;
                    int nextY = *CurseurY + 1;
                    int allow = 0;
                    for (int i=0; i<nb_accessibles; i++) { if(list[i].x == nextX && list[i].y == nextY) allow = 1;}
                    if(!allow && (nextX == startX && nextY == startY)) allow = 1;
                    if(allow) (*CurseurY)++;
                }
                DrawMoveOverlay(startX, startY, *CurseurX, *CurseurY, map);
                break;

            case '\n':
            case '\r':
            case KEY_ENTER:
                if (DeplacementValide(map, startX, startY, *CurseurX, *CurseurY)) {
                    CaseAccessible list[Hauteur * Largeur];
                    int nb = GetAccessibleCases(map, startX, startY, selectedUnit->pm, list);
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
                        selectedUnit->pm = pmRestants;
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

    case STATE_ATTACK: {
        int startX = selectedUnitX;
        int startY = selectedUnitY;
        
        // Liste des cases adjacentes
        int ds[6][2];
        GetVoisins(startX, startY, ds);
        
        switch (ch) {

            case KEY_LEFT:
                if (*CurseurX > 0) {
                    int nextX = *CurseurX - 1;
                    int nextY = *CurseurY;
                    int allow = 0;
                    for (int i=0; i<6; i++) { if((startX + ds[i][0]) == nextX && (startY + ds[i][1]) == nextY) allow = 1;}
                    if(!allow && (nextX == startX && nextY == startY)) allow = 1;
                    if(allow) (*CurseurX)--;
                }
                break;

            case KEY_RIGHT:
                if (*CurseurX < Largeur - 1) {
                    int nextX = *CurseurX + 1;
                    int nextY = *CurseurY;
                    int allow = 0;
                    for (int i=0; i<6; i++) { if((startX + ds[i][0]) == nextX && (startY + ds[i][1]) == nextY) allow = 1;}
                    if(!allow && (nextX == startX && nextY == startY)) allow = 1;
                    if(allow) (*CurseurX)++;
                }
                break;

            case KEY_UP:
                if (*CurseurY > 0) {
                    int nextX = *CurseurX;
                    int nextY = *CurseurY - 1;
                    int allow = 0;
                    for (int i=0; i<6; i++) { if((startX + ds[i][0]) == nextX && (startY + ds[i][1]) == nextY) allow = 1;}
                    if(!allow && (nextX == startX && nextY == startY)) allow = 1;
                    if(allow) (*CurseurY)--;
                }
                break;

            case KEY_DOWN:
                if (*CurseurY < Hauteur - 1) {
                    int nextX = *CurseurX;
                    int nextY = *CurseurY + 1;
                    int allow = 0;
                    for (int i=0; i<6; i++) { if((startX + ds[i][0]) == nextX && (startY + ds[i][1]) == nextY) allow = 1;}
                    if(!allow && (nextX == startX && nextY == startY)) allow = 1;
                    if(allow) (*CurseurY)++;
                }
                break;

            case '\n':
            case KEY_ENTER:
                // Logique d'attaque à faire ici
                currentState = STATE_MAP;
                break;

            case 27:
                currentState = STATE_UNIT_MENU;
                *CurseurX = selectedUnitX;
                *CurseurY = selectedUnitY;
                break;
        }
        break;
    }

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
                if (current_tech != NULL && ConfirmMenu(tech_tree, "Voulez-vous debloquer cette technologie ?")) {
                    werase(bottom_ui);
                    box(bottom_ui, 0, 0);

                    mvwprintw(bottom_ui, 1, 2, "[DEBUG] Tech: %s", current_tech->name);
                    mvwprintw(bottom_ui, 2, 2, "Cost: %d | Sci: %d", current_tech->cost, game->science_totale);
                    mvwprintw(bottom_ui, 3, 2, "Status: %d (0=done,1=ok,>1=locked)", current_tech->status);

                    if (current_tech->status > 1) {
                        mvwprintw(bottom_ui, 4, 2, "-> BLOQUEE (prerequis manquants)");
                    } else if (current_tech->status == 0) {
                        mvwprintw(bottom_ui, 4, 2, "-> DEJA DEBLOQUEE");
                    } else if (current_tech->cost > game->science_totale) {
                        mvwprintw(bottom_ui, 4, 2, "-> PAS ASSEZ DE SCIENCE");
                    } else {
                        mvwprintw(bottom_ui, 4, 2, "-> OK DEBLOQUABLE");
                    }

                    if (current_tech->status == 1 && current_tech->cost <= game->science_totale) {
                        unlock_current_tech(game);
                        mvwprintw(bottom_ui, 6, 2, "[DEBUG] UNLOCK EFFECTUE");
                    } else {
                        mvwprintw(bottom_ui, 6, 2, "[DEBUG] UNLOCK REFUSE");
                    }

                    mvwprintw(bottom_ui, 7, 2, "ptr: %p", current_tech);
                    wrefresh(bottom_ui);
                    wgetch(bottom_ui);
                }
                break;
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
