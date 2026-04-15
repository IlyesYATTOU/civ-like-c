#include "deplacement.h"
#include <stdio.h>
#include <stdlib.h>

Noeux Nodes[Hauteur][Largeur];
Noeux* OpenList[Hauteur * Largeur];
int OpenListCompteur = 0;

int ClosedList[Hauteur][Largeur];
int Chemin[Hauteur][Largeur];


int distanceHexa(int x1, int y1, int x2, int y2) {
    int col1 = y1;
    int row1 = x1;

    int col2 = y2;
    int row2 = x2;

    int x1_cube = col1 - (row1 - (row1 & 1)) / 2;
    int z1_cube = row1;
    int y1_cube = -x1_cube - z1_cube;

    int x2_cube = col2 - (row2 - (row2 & 1)) / 2;
    int z2_cube = row2;
    int y2_cube = -x2_cube - z2_cube;

    int dx = abs(x1_cube - x2_cube);
    int dy = abs(y1_cube - y2_cube);
    int dz = abs(z1_cube - z2_cube);

    return (dx + dy + dz) / 2;
}

int DeplacementValide(Map* map, int x, int y) {
    if (x < 0 || x >= Hauteur || y < 0 || y >= Largeur) return 0;
    if (map->cases[y][x].TypeDeTerrain == Eau) return 0;
    return 1;
}

void GetVoisins(int x, int y, int voisin[6][2]) {
    int VoisinPaire[6][2] = {{-1,0},{-1,-1},{0,1},{1,0},{0,-1},{1,-1}};
    int VoisinImpaire[6][2] = {{-1,0},{-1,1},{0,1},{1,0},{0,-1},{1,1}};

    for (int i = 0; i < 6; i++) {
        if (x % 2 == 0) {
            voisin[i][0] = x + VoisinPaire[i][0];
            voisin[i][1] = y + VoisinPaire[i][1];
        } else {
            voisin[i][0] = x + VoisinImpaire[i][0];
            voisin[i][1] = y + VoisinImpaire[i][1];
        }
    }
}

void GetVoisins2(int x, int y, int voisin2[12][2]) {
    int VoisinPaire2[12][2] = {{0,-2},{1,-2},{2,-1},{2,0},{2,1},{1,2},{0,2},{-1,2},{-2,1},{-2,0},{-2,-1},{-1,-2}};
    int VoisinImpaire2[12][2] = {{0,-2},{1,-1},{2,0},{1,1},{0,2},{-1,1},{-2,0},{-1,-1},{0,-2},{1,-2},{2,-1},{1,0}};

    for (int i = 0; i < 12; i++) {
        if (x % 2 == 0) {
            voisin2[i][0] = x + VoisinPaire2[i][0];
            voisin2[i][1] = y + VoisinPaire2[i][1];
        } else {
            voisin2[i][0] = x + VoisinImpaire2[i][0];
            voisin2[i][1] = y + VoisinImpaire2[i][1];
        }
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
    while (i > 0 && OpenList[i-1]->f > n->f) {
        OpenList[i] = OpenList[i-1];
        i--;
    }
    OpenList[i] = n;
    OpenListCompteur++;
}

Noeux* MinOpenList() {
    if (OpenListCompteur == 0) return NULL;

    Noeux* min = OpenList[0];

    for (int i = 1; i < OpenListCompteur; i++) {
        OpenList[i-1] = OpenList[i];
    }

    OpenListCompteur--;
    return min;
}

void ExploVoisins(Map* map, Noeux* noeux, int Xvoulue, int Yvoulue) {
    int voisins[6][2];
    GetVoisins(noeux->x, noeux->y, voisins);

    for (int i = 0; i < 6; i++) {
        int x = voisins[i][0];
        int y = voisins[i][1];

        if (!DeplacementValide(map, x, y)) continue;
        if (ClosedList[x][y]) continue;

        Noeux* voisin = &Nodes[x][y];

        int tentative_g = noeux->g + CoutTerrain(map->cases[x][y].TypeDeTerrain);

        if (tentative_g < voisin->g) {
            voisin->g = tentative_g;
            voisin->h = distanceHexa(x, y, Xvoulue, Yvoulue);
            voisin->f = voisin->g + voisin->h;
            voisin->parent = noeux;

            AjouterOpenList(voisin);
        }
    }
}

Noeux* AStar(Map* map, int xStart, int yStart, int xVoulue, int yVoulue) {
    if (!DeplacementValide(map, xStart, yStart) || !DeplacementValide(map, xVoulue, yVoulue)) {
        return NULL;
    }

    OpenListCompteur = 0;

    for (int i = 0; i < Hauteur; i++) {
        for (int j = 0; j < Largeur; j++) {
            Nodes[i][j].x = i;
            Nodes[i][j].y = j;
            Nodes[i][j].g = 999999;
            Nodes[i][j].f = 999999;
            Nodes[i][j].parent = NULL;
            ClosedList[i][j] = 0;
            Chemin[i][j] = 0;
        }
    }

    Noeux* start = &Nodes[xStart][yStart];
    start->g = 0;
    start->h = distanceHexa(xStart, yStart, xVoulue, yVoulue);
    start->f = start->g + start->h;

    AjouterOpenList(start);

    while (OpenListCompteur > 0) {
        Noeux* current = MinOpenList();

        if (ClosedList[current->x][current->y]) continue;

        if (current->x == xVoulue && current->y == yVoulue) {
            return current;
        }

        ClosedList[current->x][current->y] = 1;

        ExploVoisins(map, current, xVoulue, yVoulue);
    }

    return NULL;
}

void MarquerChemin(Noeux* goal) {
    while (goal != NULL) {
        Chemin[goal->x][goal->y] = 1;
        goal = goal->parent;
    }
}

void AfficherChemin(Noeux* noeux) {
    if (noeux == NULL) {
        printf("Aucun chemin trouvé.\n");
        return;
    }
    printf("Chemin trouvé :\n");
    while (noeux != NULL) {
        printf("(%d, %d) -> ", noeux->x, noeux->y);
        noeux = noeux->parent;
    }
    printf("Destination atteinte.\n");
}

void PrintMapChemin(Map* map) {
    for (int i = 0; i < Hauteur; i++) {
        if (i % 2 == 1) printf(" ");
        for (int j = 0; j < Largeur; j++) {
            if (Chemin[i][j]) {
                printf("X ");
            } else {
                switch (map->cases[i][j].TypeDeTerrain) {
                    case Plaine: printf(". "); break;
                    case Foret: printf("F "); break;
                    case Montagne: printf("M "); break;
                    case Eau: printf("E "); break;
                    case Desert: printf("D "); break;
                    case Toundra: printf("T "); break;
                }
            }
        }
        printf("\n");
    }
}
