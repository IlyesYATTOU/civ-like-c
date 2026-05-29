#include "deplacement.h"
#include "barbares.h"
#include "technologies.h"
#include <stdio.h>
#include <stdlib.h>
#include "client/render.h"

Noeux Nodes[Hauteur][Largeur];
Noeux* OpenList[Hauteur * Largeur];
int OpenListCompteur = 0;

int ClosedList[Hauteur][Largeur];
int Chemin[Hauteur][Largeur];



int distanceHexa(int x1, int y1, int x2, int y2) {
    // Odd-q: col = x, row = y
    int col1 = x1;
    int row1 = y1;
    int col2 = x2;
    int row2 = y2;

    // Conversion Odd-q vers coordonnées cubiques
    int x1_cube = col1;
    int z1_cube = row1 - (col1 - (col1 & 1)) / 2;  // Décalage basé sur colonne
    int y1_cube = -x1_cube - z1_cube;

    int x2_cube = col2;
    int z2_cube = row2 - (col2 - (col2 & 1)) / 2;
    int y2_cube = -x2_cube - z2_cube;

    int dx = abs(x1_cube - x2_cube);
    int dy = abs(y1_cube - y2_cube);
    int dz = abs(z1_cube - z2_cube);

    return (dx + dy + dz) / 2;
}

int DeplacementValide(Map* map,
                      int x, int y,
                      int xDest, int yDest)
{
    // Hors de la map
        int map_height = map_effective_height(map);
        int map_width = map_effective_width(map);
        if (x < 0 || x >= map_width || y < 0 || y >= map_height) {
        return 0;
    }

    // Terrain infranchissable
    if (map->cases[y][x].TypeDeTerrain == Eau) {
        return 0;
    }

    // Une unité bloque la case
    // sauf si c'est la destination finale
    if (map->cases[y][x].unit != NULL &&
        !(x == xDest && y == yDest))
    {
        return 0;
    }

    return 1;
}

void GetVoisins(int x, int y, int voisin[6][2]) {

    // Odd-q: colonne impaire décalée vers le bas
    // [0]=x(col) [1]=y(row)

    if (x % 2 == 0) {

        voisin[0][0] = x + 1;
        voisin[0][1] = y;       // Droite

        voisin[1][0] = x - 1;
        voisin[1][1] = y;       // Gauche

        voisin[2][0] = x;
        voisin[2][1] = y - 1;   // Haut

        voisin[3][0] = x;
        voisin[3][1] = y + 1;   // Bas

        voisin[4][0] = x - 1;
        voisin[4][1] = y - 1;   // Haut-Gauche

        voisin[5][0] = x + 1;
        voisin[5][1] = y - 1;   // Haut-Droite

    } else {

        voisin[0][0] = x + 1;
        voisin[0][1] = y;       // Droite

        voisin[1][0] = x - 1;
        voisin[1][1] = y;       // Gauche

        voisin[2][0] = x;
        voisin[2][1] = y - 1;   // Haut

        voisin[3][0] = x;
        voisin[3][1] = y + 1;   // Bas

        voisin[4][0] = x - 1;
        voisin[4][1] = y + 1;   // Bas-Gauche

        voisin[5][0] = x + 1;
        voisin[5][1] = y + 1;   // Bas-Droite
    }
}

int CoutTerrain(Terrain terrain) {
    switch (terrain) {
        case Plaine: return 1;
        case Foret: return 2;
        case Montagne: return 3;
        case Eau: return 999;
        case Desert: return 1;
        case Toundra: return 1;
    }

    return 999;
}

void AjouterOpenList(Noeux* n) {
    int i = OpenListCompteur;

    while (i > 0 && OpenList[i - 1]->f > n->f) {
        OpenList[i] = OpenList[i - 1];
        i--;
    }

    OpenList[i] = n;
    OpenListCompteur++;
}

Noeux* MinOpenList() {
    if (OpenListCompteur == 0) return NULL;

    Noeux* min = OpenList[0];

    for (int i = 1; i < OpenListCompteur; i++) {
        OpenList[i - 1] = OpenList[i];
    }

    OpenListCompteur--;

    return min;
}

int GetAccessibleCases(Map* map, int startX, int startY, int PMmax, CaseAccessible* list) {
    if (!DeplacementValide(map, startX, startY, startX, startY)) {
        return 0;
    }

    int map_height = map_effective_height(map);
    int map_width = map_effective_width(map);
    int compte = 0;

    OpenListCompteur = 0;

    for (int y = 0; y < map_height; y++) {
        for (int x = 0; x < map_width; x++) {
            Nodes[y][x].x = x;
            Nodes[y][x].y = y;
            Nodes[y][x].g = 999999;
            Nodes[y][x].f = 999999;
            Nodes[y][x].parent = NULL;
            ClosedList[y][x] = 0;
        }
    }

    Noeux* start = &Nodes[startY][startX];
    start->g = 0;
    start->f = 0;
    AjouterOpenList(start);

    while (OpenListCompteur > 0) {
        Noeux* current = MinOpenList();

        if (ClosedList[current->y][current->x]) {
            continue;
        }

        ClosedList[current->y][current->x] = 1;

        if (current->x != startX || current->y != startY) {
            list[compte].x = current->x;
            list[compte].y = current->y;
            list[compte].pmRestant = PMmax - current->g;
            compte++;
        }

        if ((current->x != startX || current->y != startY)
            && map->cases[current->y][current->x].unit != NULL) {
            continue;
        }

        int voisins[6][2];
        GetVoisins(current->x, current->y, voisins);

        for (int i = 0; i < 6; i++) {
            int x = voisins[i][0];
            int y = voisins[i][1];

            if (!DeplacementValide(map, x, y, x, y)) {
                continue;
            }
            if (ClosedList[y][x]) {
                continue;
            }

            int cout = CoutTerrain(map->cases[y][x].TypeDeTerrain);
            int tentative_g = current->g + cout;
            if (tentative_g > PMmax) {
                continue;
            }

            Noeux* voisin = &Nodes[y][x];
            if (tentative_g < voisin->g) {
                voisin->g = tentative_g;
                voisin->f = tentative_g;
                voisin->parent = current;
                AjouterOpenList(voisin);
            }
        }
    }

    return compte;
}

void ExploVoisins(Map* map, Noeux* noeux, int Xvoulue, int Yvoulue, int PMmax, int is_ally) {
    int voisins[6][2];
    GetVoisins(noeux->x, noeux->y, voisins);

    for (int i = 0; i < 6; i++) {
        int x = voisins[i][0];
        int y = voisins[i][1];

        if (!DeplacementValide(map, x, y, Xvoulue, Yvoulue)) continue;
        if (ClosedList[y][x]) continue;
        if (map->cases[y][x].unit != NULL && is_ally == map->cases[y][x].unit->ally) continue;

        int tentative_g = noeux->g + CoutTerrain(map->cases[y][x].TypeDeTerrain);
        Noeux* voisin = &Nodes[y][x];

        if (tentative_g > PMmax) continue;

        if (tentative_g < voisin->g) {
            voisin->g = tentative_g;
            voisin->h = distanceHexa(x, y, Xvoulue, Yvoulue);
            voisin->f = voisin->g + voisin->h;
            voisin->parent = noeux;
            AjouterOpenList(voisin);
        }
    }
}

Noeux* AStar(Map* map, int xStart, int yStart, int xVoulue, int yVoulue, int PMmax, int is_ally) {
    if (!DeplacementValide(map, xVoulue, yVoulue, xVoulue, yVoulue)) {
        return NULL;
    }

    int map_height = map_effective_height(map);
    int map_width = map_effective_width(map);
    OpenListCompteur = 0;

    for (int y = 0; y < map_height; y++) {
        for (int x = 0; x < map_width; x++) {
            Nodes[y][x].x = x;
            Nodes[y][x].y = y;
            Nodes[y][x].g = 999999;
            Nodes[y][x].f = 999999;
            Nodes[y][x].parent = NULL;
            ClosedList[y][x] = 0;
            Chemin[y][x] = 0;
        }
    }

    Noeux* start = &Nodes[yStart][xStart];
    start->g = 0;
    start->h = distanceHexa(xStart, yStart, xVoulue, yVoulue);
    start->f = start->g + start->h;
    AjouterOpenList(start);

    while (OpenListCompteur > 0) {
        Noeux* current = MinOpenList();

        if (ClosedList[current->y][current->x]) {
            continue;
        }

        if (current->x == xVoulue && current->y == yVoulue) {
            return current;
        }

        ClosedList[current->y][current->x] = 1;
        ExploVoisins(map, current, xVoulue, yVoulue, PMmax, is_ally);
    }

    return NULL;
}

void MarquerChemin(Noeux* goal) {
    while (goal != NULL) {
        Chemin[goal->y][goal->x] = 1;
        goal = goal->parent;
    }
}

int ReturnChemin(Noeux* noeux, Point path[]) {
    int count = 0;
    while (noeux != NULL) {
        path[count].x = noeux->x;
        path[count].y = noeux->y;
        noeux = noeux->parent;
        count++;
    }
    return count;
}

void PrintMapChemin(Map* map) {
    int map_height = map_effective_height(map);
    int map_width = map_effective_width(map);

    for (int y = 0; y < map_height; y++) {
        if (y % 2 == 1) {
            printf(" ");
        }

        for (int x = 0; x < map_width; x++) {
            if (Chemin[y][x]) {
                printf("X ");
            } else {
                switch (map->cases[y][x].TypeDeTerrain) {
                    case Plaine:   printf(". "); break;
                    case Foret:    printf("F "); break;
                    case Montagne: printf("M "); break;
                    case Eau:      printf("E "); break;
                    case Desert:   printf("D "); break;
                    case Toundra:  printf("T "); break;
                }
            }
        }

        printf("\n");
    }
}

void MoveUnitToCase(Game* game, Map* map, Unit* unit, int x, int y)
{
    map->cases[y][x].unit = unit;
    map->cases[unit->y][unit->x].unit = NULL;
    unit->x = x;
    unit->y = y;
    if (map->cases[y][x].camp != NULL && unit->ally == 1)
    {
        destroy_camp(x, y, map, game);
    }
}

void MoveUnitToDestination(Game* game, Map* map, Unit* unit, int x_destination, int y_destination) {
    if (unit == NULL || map == NULL || game == NULL) return;
    if (!DeplacementValide(map, x_destination, y_destination, x_destination, y_destination)) return;

    int x_start = unit->x;
    int y_start = unit->y;

    if (x_start == x_destination && y_start == y_destination) return;

     /* Compute full path to destination (do not limit by current PM),
         movement will be limited when applying steps below using unit->pm. */
     Noeux* node = AStar(map, x_start, y_start, x_destination, y_destination, 99999, unit->ally);
    if (node == NULL) return;

    Point chemin[500];
    int k = ReturnChemin(node, chemin);
    if (k <= 1) return;

    for (int i = k - 2; i >= 0; i--) {
        int next_x = chemin[i].x;
        int next_y = chemin[i].y;

        int cout = CoutTerrain(map->cases[next_y][next_x].TypeDeTerrain);
        if (unit->pm < cout) break;

        unit->pm -= cout;

        if (map->cases[next_y][next_x].unit != NULL) {
            Unit* target_unit = map->cases[next_y][next_x].unit;
            if (target_unit->ally != unit->ally) {
                fightclub(unit->x, unit->y, next_x, next_y, map, game);
                if (map->cases[next_y][next_x].unit == NULL) {
                    MoveUnitToCase(game, map, unit, next_x, next_y);
                } else {
                    break;
                }
            } else {
                break;
            }
        } else if (map->cases[next_y][next_x].ville != NULL && unit->ally == 0) {
            fightclub(unit->x, unit->y, next_x, next_y, map, game);
            if (map->cases[next_y][next_x].ville == NULL) {
                MoveUnitToCase(game, map, unit, next_x, next_y);
            } else {
                break;
            }
        } else {
            MoveUnitToCase(game, map, unit, next_x, next_y);
        }
    }
}
