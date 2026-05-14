#include "deplacement.h"
#include <stdio.h>
#include <stdlib.h>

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

/**
 * @brief Vérifie si une case est traversable (dans la carte, pas eau, pas bloquée)
 * @param map Pointeur vers la carte
 * @param x Coordonnée x
 * @param y Coordonnée y
 * @return 1 si la case est traversable, 0 sinon
 */
int DeplacementValide(Map* map, int x, int y)
{
    // Vérifier les limites de la carte
    if (x < 0 || x >= Largeur || y < 0 || y >= Hauteur) {
        return 0;
    }

    // Vérifier que ce n'est pas de l'eau (terrain bloquant par défaut)
    if (map->cases[y][x].TypeDeTerrain == Eau) {
        return 0;
    }

    // Case valide et traversable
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

    if (!DeplacementValide(map, startX, startY)) {
        return 0;
    }

    int compte = 0;

    OpenListCompteur = 0;

    for (int y = 0; y < Hauteur; y++) {
        for (int x = 0; x < Largeur; x++) {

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

            if (!DeplacementValide(map, x, y)) {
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

void ExploVoisins(Map* map, Noeux* noeux, int Xvoulue, int Yvoulue, int PMmax) {

    int voisins[6][2];

    GetVoisins(noeux->x, noeux->y, voisins);

    for (int i = 0; i < 6; i++) {

        int x = voisins[i][0];
        int y = voisins[i][1];

        if (!DeplacementValide(map, x, y)) {
            continue;
        }

        if (ClosedList[y][x]) {
            continue;
        }

        Noeux* voisin = &Nodes[y][x];

        int tentative_g = noeux->g + CoutTerrain(map->cases[y][x].TypeDeTerrain);

        if (tentative_g > PMmax) {
            continue; // Les PM c'est important !
        }

        if (tentative_g < voisin->g) {

            voisin->g = tentative_g;

            voisin->h = distanceHexa(x, y, Xvoulue, Yvoulue);

            voisin->f = voisin->g + voisin->h;

            voisin->parent = noeux;

            AjouterOpenList(voisin);
        }
    }
}

Noeux* AStar(Map* map, int xStart, int yStart, int xVoulue, int yVoulue, int PMmax) {

    if (!DeplacementValide(map, xStart, yStart)
        || !DeplacementValide(map, xVoulue, yVoulue)) {
        return NULL;
    }

    OpenListCompteur = 0;

    for (int y = 0; y < Hauteur; y++) {
        for (int x = 0; x < Largeur; x++) {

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

        ExploVoisins(map, current, xVoulue, yVoulue, PMmax);
    }
    return NULL;
}

void MarquerChemin(Noeux* goal) {

    while (goal != NULL) {

        Chemin[goal->y][goal->x] = 1;

        goal = goal->parent;
    }
}

int ReturnChemin(Noeux* noeux, Point path[]) { // on se rapelle que le chemin donne est a l'envers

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

    for (int y = 0; y < Hauteur; y++) {

        if (y % 2 == 1) {
            printf(" ");
        }

        for (int x = 0; x < Largeur; x++) {

            if (Chemin[y][x]) {

                printf("X ");

            } else {

                switch (map->cases[y][x].TypeDeTerrain) {

                    case Plaine:
                        printf(". ");
                        break;

                    case Foret:
                        printf("F ");
                        break;

                    case Montagne:
                        printf("M ");
                        break;

                    case Eau:
                        printf("E ");
                        break;

                    case Desert:
                        printf("D ");
                        break;

                    case Toundra:
                        printf("T ");
                        break;
                }
            }
        }

        printf("\n");
    }
}


int MoveUnit(Map* map, Unit* unit, int xDest, int yDest) {

    if (unit == NULL || map == NULL) {
        return 0;
    }

    // Valider que la destination est accessible
    if (!DeplacementValide(map, xDest, yDest)) {
        return 0;
    }

    Noeux* goal = AStar(map, unit->x, unit->y, xDest, yDest, unit->pm);

    if (goal == NULL || goal->g > unit->pm) {
        return 0;
    }

    MarquerChemin(goal);

    Point path[Hauteur * Largeur];
    int pathLength = ReturnChemin(goal, path);

    if (pathLength <= 0) {
        return 0;
    }

    // Récupérer l'ancienne position
    int oldX = unit->x;
    int oldY = unit->y;

    // Parcourir le chemin du départ à l'arrivée (pathLength-1 à 0 car ReturnChemin retourne le chemin inversé)
    for (int i = pathLength - 1; i >= 0; i--) {
        unit->x = path[i].x;
        unit->y = path[i].y;
    }

    // Soustraire le coût réel du déplacement (goal->g est le coût total)
    unit->pm -= goal->g;

    // Mettre à jour les pointeurs de la carte
    map->cases[oldY][oldX].unit = NULL;
    map->cases[unit->y][unit->x].unit = unit;

    return 1;
}