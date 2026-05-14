#ifndef DEPLACEMENT_H
#define DEPLACEMENT_H

#include "map.h"

typedef struct {
    int x, y;
} Point;

typedef struct Noeux { //Noeud pour A* qui contient les coordonnées, les coûts g, h, f et un pointeur vers le parent
    int x, y;
    int g, h, f; // g = coût depuis le départ, h = heuristique (distance estimée jusqu'à la destination), f = g + h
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

/**
 * @brief Vérifie si une case est traversable (dans la carte, pas eau)
 * @param map Pointeur vers la carte
 * @param x Coordonnée x
 * @param y Coordonnée y
 * @return 1 si la case est traversable, 0 sinon
 */
int DeplacementValide(Map* map, int x, int y);
void GetVoisins(int x, int y, int voisin[6][2]);
void GetVoisins2(int x, int y, int voisin2[12][2]);
int CoutTerrain(Terrain terrain);

void AjouterOpenList(Noeux* n);
Noeux* MinOpenList();

//A*
//  Retourne un pointeur vers le noeud final si un chemin est trouvé, sinon NULL.
//  xStart, yStart : coordonnées de départ
//  xVoulue, yVoulue : coordonnées d'arrivée

void ExploVoisins(Map* map, Noeux* noeux, int Xvoulue, int Yvoulue, int PMmax);

/**
 * @brief Implémente l'algorithme A* pour trouver le chemin le plus court entre deux points sur la carte.
 * @param map Pointeur vers la carte.
 * @param xStart Coordonnée x du point de départ.
 * @param yStart Coordonnée y du point de départ.
 * @param xVoulue Coordonnée x du point d'arrivée.
 * @param yVoulue Coordonnée y du point d'arrivée.
 * @param PMmax Nombre maximum de points de mouvement disponibles.
 * @return Pointeur vers le noeud final si un chemin est trouvé, sinon NULL.
 */

Noeux* AStar(Map* map, int xStart, int yStart, int xVoulue, int yVoulue, int PMmax); 

//marquage
int ReturnChemin(Noeux* goal, Point path[]); // Remplit le tableau path avec les coordonnées du chemin trouvé, retourne le nombre de points dans le chemin
void PrintMapChemin(Map* map);
void AfficherChemin(Noeux* noeux);

/**
 * @brief Déplace une unité vers une destination en calculant le chemin optimal.
 * @param map Pointeur vers la carte.
 * @param unit Pointeur vers l'unité à déplacer.
 * @param xDest Coordonnée x de la destination.
 * @param yDest Coordonnée y de la destination.
 * @return 1 si le déplacement a réussi, 0 sinon.
 */
int MoveUnit(Map* map, Unit* unit, int xDest, int yDest);

#endif
