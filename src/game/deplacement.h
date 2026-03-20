#ifndef DEPLACEMENT_H
#define DEPLACEMENT_H

#include "map.h"
#define MaxNoeux Hauteur*Largeur

typedef struct Noeux {
    int x;
    int y;

    int g; // cout depuis le start
    int h;// distance exa
    int f; // g + h

    struct Noeux* parent;
} Noeux;

extern Noeux* OpenList[MaxNoeux]; // Liste des noeux à explorer
extern int OpenListCompteur; 
extern int ClosedList[Hauteur][Largeur]; // 0 si pas dans la closed list, 1 sinon



int distanceHexa(int x1, int y1, int x2, int y2);
int DeplacementValide(Map* map, int x, int y);
void GetVoisins(int x, int y, int voisin[6][2]);
int CoutTerrain(Terrain terrain);
void AjouterOpenList(Noeux* Noeux);
void ExploVoisins(Map* map, Noeux* noeux, int Xvoulue, int Yvoulue);
Noeux* MinOpenList();
Noeux* AStar(Map* map, int xStart, int yStart, int xVoulue, int yVoulue);
void AfficherChemin(Noeux* noeux);
void MarquerChemin(Noeux* noeux);
void PrintMapChemin(Map* map);
void FreeOpenList();
void FreeChemin(Noeux* noeux);
#endif
