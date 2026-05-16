#ifndef DEPLACEMENT_H
#define DEPLACEMENT_H

#include "map.h"

typedef struct {
    int x, y;
} Point;

typedef struct Noeux { //Noeud pour A* qui contient les coordonnées, les coûts g, h, f et un pointeur vers le parent
    int x, y;
    int g, h, f;
    struct Noeux* parent;
} Noeux;
    
extern Noeux Nodes[Hauteur][Largeur];
extern Noeux* OpenList[Hauteur * Largeur];
extern int OpenListCompteur;
extern int ClosedList[Hauteur][Largeur];

typedef struct CaseAccessible {
    int x;
    int y;
    int pmRestant;
} CaseAccessible;

int GetAccessibleCases(Map* map, int startX, int startY, int PMmax, CaseAccessible* list);

int distanceHexa(int x1, int y1, int x2, int y2);
int DeplacementValide(Map* map, int x, int y, int xDest, int yDest);
void GetVoisins(int x, int y, int voisin[6][2]);
void GetVoisins2(int x, int y, int voisin2[12][2]);
int CoutTerrain(Terrain terrain);

void AjouterOpenList(Noeux* n);
Noeux* MinOpenList();

//A*
//  Retourne un pointeur vers le noeud final si un chemin est trouvé, sinon NULL.
//  xStart, yStart : coordonnées de départ
//  xVoulue, yVoulue : coordonnées d'arrivée

void ExploVoisins(Map* map, Noeux* noeux, int Xvoulue, int Yvoulue, int PMmax, int is_ally);
Noeux* AStar(Map* map, int xStart, int yStart, int xVoulue, int yVoulue, int PMmax, int is_ally);

//marquage
int ReturnChemin(Noeux* goal, Point path[]); // Remplit le tableau path avec les coordonnées du chemin trouvé, retourne le nombre de points dans le chemin
void PrintMapChemin(Map* map);
void AfficherChemin(Noeux* noeux);

void MoveUnitToCase(Game* game, Map* map, Unit* unit, int x, int y);
void MoveUnitToDestination(Game* game, Map* map, Unit* unit, int x_destination, int y_destination);

#endif
