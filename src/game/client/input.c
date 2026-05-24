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
#include "../unit.h"
#include "render/adminmode.h"
#include "../building.h"
#include "../cities.h"
#include "../barbares.h"
#include "../sauvegarde.h"

// Recherche du voisin dans une direction relative (0=UP,1=DOWN,2=LEFT,3=RIGHT)
static TechNode* FindNeighborInDirection(TechNode* cur, int dir) {
    if (!cur) return NULL;
    int best = -1;
    int bestScore = 9235780;
    for (int i = 0; i < NodeCount; i++) {
        TechNode* n = &nodes[i];
        if (n == cur || n->depth == 0) continue;

        int dx = n->depth - cur->depth;
        int dy = n->posY - cur->posY;

        int primary = 0;
        int secondary = abs(dx) + abs(dy);

        switch (dir) {
            case 0: // UP
                if (dy >= 0) continue;
                primary = -dy; // positive distance upward
                secondary = abs(dx);
                break;
            case 1: // DOWN
                if (dy <= 0) continue;
                primary = dy;
                secondary = abs(dx);
                break;
            case 2: // LEFT
                if (dx >= 0) continue;
                primary = -dx;
                secondary = abs(dy);
                break;
            case 3: // RIGHT
                if (dx <= 0) continue;
                primary = dx;
                secondary = abs(dy);
                break;
            default:
                continue;
        }

        int score = primary * 1000 + secondary;
        if (score < bestScore) {
            bestScore = score;
            best = i;
        }
    }

    if (best == -1) return NULL;
    return &nodes[best];
}

// Vérifie si une case est valide pour l'attaque (contient un ennemi ou est adjacente à un ennemi)
static int is_attackable(int x, int y, Map* map) {
    int map_height = map_effective_height(map);
    int map_width = map_effective_width(map);
    if (x < 0 || x >= map_width || y < 0 || y >= map_height) return 0;
    
    // Vérifier si la case elle-même contient un ennemi
    Unit* unit = map->cases[y][x].unit;
    if (unit != NULL && unit->ally == 0) {
        return 1;
    }
    
    // Vérifier les 6 cases adjacentes pour un ennemi
    int voisins[6][2];
    GetVoisins(x, y, voisins);
    
    for (int i = 0; i < 6; i++) {
        int adj_x = x + voisins[i][0];
        int adj_y = y + voisins[i][1];
        
        if (adj_x >= 0 && adj_x < map_width && adj_y >= 0 && adj_y < map_height) {
            Unit* adjacent_unit = map->cases[adj_y][adj_x].unit;
            if (adjacent_unit != NULL && adjacent_unit->ally == 0) {
                return 1;
            }
        }
    }
    
    return 0;
}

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
                if (*CurseurX < map_effective_width(map) - 1) (*CurseurX)++;
                break;

            case KEY_UP:
                if (*CurseurY > 0) (*CurseurY)--;
                break;

            case KEY_DOWN:
                if (*CurseurY < map_effective_height(map) - 1) (*CurseurY)++;
                break;
            
            case 'o': // CTRL + S
            case 'O':
                save_game(game, map,"save.csv");
                SetBottomMessage("Partie sauvegardee", 30);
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

            case 'p':
            case 'P':
                if (AdminModeIsEnabled()) {
                    AdminModeTeleport(map, CurseurX, CurseurY);
                    SetBottomMessage("Admin: Teleportation execute", 20);
                }
                break;

            case 'i':
            case 'I':
                if (AdminModeIsEnabled()) {
                    AdminModeInspectTile(map, game, *CurseurX, *CurseurY);
                }
                break;

            case 'b':
            case 'B':
                if (AdminModeIsEnabled()) {
                    Map* m = map;
                    int x = *CurseurX;
                    int y = *CurseurY;
                    Ville* v = m->cases[y][x].ville;
                    v->food_total += 100;
                    v->production += 100;

                    SetBottomMessage("Admin: +100 nourriture et production pour la ville", 20);
                }
                break;

            case '\n':
            case KEY_ENTER:
                if (map->cases[*CurseurY][*CurseurX].unit != NULL) {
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
                    CityMenuSelection = 0;
                    selectedCityX = *CurseurX;
                    selectedCityY = *CurseurY;
                    if (HEX_W <= 4) {
                        AdjustHexZoom(1);
                    }
                    CameraCenterCity(*CurseurX, *CurseurY);
                }
                break;

            case 't':
            case 'T':
                currentState = STATE_TECH;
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

            case KEY_DOWN:
                CityMenuSelection++;
                if (CityMenuSelection > 1) CityMenuSelection = 1;
                break;
            case KEY_UP:
                CityMenuSelection--;
                if (CityMenuSelection < 0) CityMenuSelection = 0;
                break;

            case '\n':
            case KEY_ENTER:
                if (CityMenuSelection == 0) { // on veut produire une unité
                    currentState = STATE_CREATEUNIT_MENU;
                    UnitCreationMenuSelection = 0;
                    CreateUnitConfirmSelection = 0;
                }
                if (CityMenuSelection == 1) { // on veut construire un bâtiment
                    currentState = STATE_BUILDING_MENU;
                    BuildingMenuSelection = 0;
                    BuildingConfirmSelection = 0;
                }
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

    case STATE_CREATEUNIT_MENU:
        switch(ch) {
            case 27: //echap
                currentState = STATE_CITY_MENU;
                break;
            
            case KEY_LEFT:
                if (UnitCreationMenuSelection > 0) UnitCreationMenuSelection--;
                break;
            case KEY_RIGHT:
                if (UnitCreationMenuSelection < NB_UNIT_TYPES - 1) UnitCreationMenuSelection++;
                break;
            case KEY_UP:
                CreateUnitConfirmSelection = 0;
                break;
            case KEY_DOWN:
                CreateUnitConfirmSelection = 1;
                break;
            case '\n':
            case KEY_ENTER:
                if (CreateUnitConfirmSelection == 1) {
                    currentState = STATE_CITY_MENU;
                    break;
                }

                {
                    UnitType type = (UnitCreationMenuSelection == 0) ? COLON : GUERRIER;
                    
                    if (type == COLON) {
                        city_add_project(map->cases[selectedCityY][selectedCityX].ville, Projet_Colon);
                        SetBottomMessage("Colon en cours de formation", 20);
                    } else if (type == GUERRIER) {
                        city_add_project(map->cases[selectedCityY][selectedCityX].ville, Projet_Guerrier);
                            SetBottomMessage("Guerrier en cours de formation", 20);
                    }
                }
                break;
                
        }
        break;

    case STATE_BUILDING_MENU:
        switch(ch) {
            case KEY_UP:
                BuildingMenuSelection--;
                if (BuildingMenuSelection < 0) BuildingMenuSelection = 0;
                break;

            case KEY_DOWN:
                BuildingMenuSelection++;
                if (BuildingMenuSelection > 5) BuildingMenuSelection = 5;
                break;

            case KEY_LEFT:
            case KEY_RIGHT:
                BuildingConfirmSelection = (BuildingConfirmSelection == 0) ? 1 : 0;
                break;

            case '\n':
            case KEY_ENTER:
                if (BuildingConfirmSelection == 0) {
                    int buildings[6] = {BUILDING_CASERNE, BUILDING_GRENIER, BUILDING_ATELIER, BUILDING_BIBLI, BUILDING_MARCHE, BUILDING_MURAILLE};
                    Projet_type type = buildings[BuildingMenuSelection];

                    Ville* v = map->cases[selectedCityY][selectedCityX].ville;
                    city_add_project(v, type);
                    SetBottomMessage("Projet de construction lance", 20);
                } else {
                    currentState = STATE_CITY_MENU;
                    SetBottomMessage("Construction impossible", 20);
                }
                break;

            case 27: // echap
                currentState = STATE_CITY_MENU;
                break;
        }
        break;

        
    case STATE_UNIT_MENU:
        switch (ch) {

            case KEY_UP:
            UnitMenuSelection--;
            Unit* u = map->cases[selectedUnitY][selectedUnitX].unit;
                if (u->type != COLON) {
                    if (UnitMenuSelection <= 0) UnitMenuSelection = 1;
                    break;
                }
                break;

            case KEY_DOWN:
                UnitMenuSelection++;
                if (UnitMenuSelection > 2) UnitMenuSelection = 2;
                break;

            case 27:
                currentState = STATE_MAP;
                break;

            case '\n':
            case KEY_ENTER:
                if (UnitMenuSelection == 1) currentState = STATE_MOVE;
                if (UnitMenuSelection == 2) currentState = STATE_ATTACK;
                if (UnitMenuSelection == 0) {
                Unit* u = map->cases[selectedUnitY][selectedUnitX].unit;
                city_create( game, map, u->y , u->x);
                }
                currentState = (UnitMenuSelection == 0) ? STATE_MAP : currentState; // Si on a choisi de fortifier, on retourne directement à l'état carte après l'action, sinon on reste dans le menu de l'unité pour choisir la destination ou la cible de l'attaque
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

                if (*CurseurX < map_effective_width(map) - 1) {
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
                if (*CurseurY < map_effective_height(map) - 1) {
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
                if (selectedUnit != NULL && DeplacementValide(map, *CurseurX, *CurseurY, *CurseurX, *CurseurY)) {
                    MoveUnitToDestination(game, map, selectedUnit, *CurseurX, *CurseurY);
                    //SetBottomMessage("Unite deplacee", 20);
                    currentState = STATE_MAP;
                } else {
                    SetBottomMessage("Deplacement impossible", 20);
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
        
        switch (ch) {

            case KEY_LEFT:
                if (*CurseurX > 0) {
                    int nextX = *CurseurX - 1;
                    int nextY = *CurseurY;
                    if (is_attackable(nextX, nextY, map)) {
                        (*CurseurX)--;
                    }
                }
                break;

            case KEY_RIGHT:
                if (*CurseurX < map_effective_width(map) - 1) {
                    int nextX = *CurseurX + 1;
                    int nextY = *CurseurY;
                    if (is_attackable(nextX, nextY, map)) {
                        (*CurseurX)++;
                    }
                }
                break;

            case KEY_UP:
                if (*CurseurY > 0) {
                    int nextX = *CurseurX;
                    int nextY = *CurseurY - 1;
                    if (is_attackable(nextX, nextY, map)) {
                        (*CurseurY)--;
                    }
                }
                break;

            case KEY_DOWN:
                if (*CurseurY < map_effective_height(map) - 1) {
                    int nextX = *CurseurX;
                    int nextY = *CurseurY + 1;
                    if (is_attackable(nextX, nextY, map)) {
                        (*CurseurY)++;
                    }
                }
                break;

            case '\n':
            case KEY_ENTER:
                // Vérifier qu'on attaque bien un ennemi
                if (map->cases[*CurseurY][*CurseurX].unit != NULL && 
                    map->cases[*CurseurY][*CurseurX].unit->ally == 0) {
                    fightclub(startX, startY, *CurseurX, *CurseurY, map, game);
                }
                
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

case STATE_TECH: {
    static int selected_node_idx = 1;

    if (NodeCount > 1 && tech_menu_selected == NULL) {
        tech_menu_selected = nodes[selected_node_idx].tech;
    }

    TechNode* selected_node = FindNode(tech_menu_selected);
    if (selected_node != NULL) {
        CameraCenterTech(selected_node->depth * TECH_SPACING_X + TECH_BOX_W / 2 + TECH_TREE_MARGIN_X, selected_node->posY * TECH_SPACING_Y + TECH_BOX_H / 2 + TECH_TREE_MARGIN_Y);
    }

    switch (ch) {
        case KEY_LEFT:
        case KEY_UP: {
            TechNode* cur = FindNode(tech_menu_selected);
            TechNode* n = FindNeighborInDirection(cur, (ch == KEY_LEFT) ? 2 : 0);
            if (n != NULL) {
                tech_menu_selected = n->tech;
                CameraCenterTech(n->depth * TECH_SPACING_X + TECH_BOX_W / 2 + TECH_TREE_MARGIN_X, n->posY * TECH_SPACING_Y + TECH_BOX_H / 2 + TECH_TREE_MARGIN_Y);
            }
        }
            break;

        case KEY_RIGHT:
        case KEY_DOWN: {
            TechNode* cur = FindNode(tech_menu_selected);
            TechNode* n = FindNeighborInDirection(cur, (ch == KEY_RIGHT) ? 3 : 1);
            if (n != NULL) {
                tech_menu_selected = n->tech;
                CameraCenterTech(n->depth * TECH_SPACING_X + TECH_BOX_W / 2 + TECH_TREE_MARGIN_X, n->posY * TECH_SPACING_Y + TECH_BOX_H / 2 + TECH_TREE_MARGIN_Y);
            }
        }
            break;

        case '\n':
        case '\r':
        case KEY_ENTER:
            if (tech_menu_selected != NULL && ConfirmMenu(tech_tree, "Voulez-vous debloquer cette technologie ?")) {
                unlock_tech(tech_menu_selected, game);
            }
            break;

        case 27:
            currentState = STATE_MAP;
            break;
    }

    break;
}
    }
    
    if (currentState != STATE_TECH) { 
    CameraSuivi(*CurseurX, *CurseurY); // On recentre la caméra sur le curseur après chaque mouvement, sauf si on est dans le menu des technologies où la caméra est centrée sur la technologie sélectionnée
    }

    return 0;
}
