#ifndef DEPLACEMENT_H
#define DEPLACEMENT_H

#include "map.h"   // 👈 important

typedef struct Noeux {
    int x, y;
    int g, h, f;
    struct Noeux* parent;
} Noeux;

extern Noeux Nodes[Hauteur][Largeur];
extern Noeux* OpenList[Hauteur * Largeur];
extern int OpenListCompteur;
extern int ClosedList[Hauteur][Largeur];

int distanceHexa(int x1, int y1, int x2, int y2);
int DeplacementValide(Map* map, int x, int y);
void GetVoisins(int x, int y, int voisin[6][2]);
int CoutTerrain(Terrain terrain);

void AjouterOpenList(Noeux* n);
Noeux* MinOpenList();

void ExploVoisins(Map* map, Noeux* noeux, int Xvoulue, int Yvoulue);
Noeux* AStar(Map* map, int xStart, int yStart, int xVoulue, int yVoulue);

void MarquerChemin(Noeux* goal);
void PrintMapChemin(Map* map);
void AfficherChemin(Noeux* noeux);

#endif