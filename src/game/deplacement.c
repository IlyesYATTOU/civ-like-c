#include "./map.h"
#include "./game.h"
#include "./deplacement.h"
#include <stdlib.h>
#include <stdio.h>
#define MaxNoeux Hauteur*Largeur

Noeux* OpenList[MaxNoeux]; // Liste des noeux à explorer
int OpenListCompteur = 0; 
int ClosedList[Hauteur][Largeur]; // 0 si pas dans la closed list, 1 sinon


int distanceHexa(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2); // classique calcuul de dist
}

int DeplacementValide(Map* map, int x, int y) { // Vérifie si les coordonnées sont valides

    if (x < 0 || x >= Hauteur || y < 0 || y >= Largeur) {
        return 0;
    }
    if (map->TypeDeTerrain[x][y] == Eau) {
        return 0; // pour l'instant on a pas les bateaux (il nous faut la technologie associee)
    }
    return 1;
}

void get_voisin(int x, int y, int voisin[6][2]) {
    int VoisinPaire[6][2] = {{-1, 0}, {-1, 1}, {0, 1}, {1, 0}, {0, -1}, {-1, -1}}; // Voisins pour les lignes paires
    int VoisinImpaire[6][2] = {{-1, 0}, {0, 1}, {1, 1}, {1, 0}, {1, -1}, {0, -1}}; // Voisins pour les lignes impaires


    for (int i = 0; i<6; i++) {
        if (x % 2 == 0) {
            voisin[i][0] = x + VoisinPaire[i][0]; // Calcul des coordonnées du voisin
            voisin[i][1] = y + VoisinPaire[i][1];
        } else {
            voisin[i][0] = x + VoisinImpaire[i][0];
            voisin[i][1] = y + VoisinImpaire[i][1];
        }
    }
}

int CoutTerrain(Terrain terrain) {
    switch (terrain) { // Retourne le coût de déplacement en fonction du type de terrain
        case Plaine: return 1; 
        case Foret: return 2;
        case Montagne: return 3;
        case Eau: return 999; 
        case Desert: return 2;
        case Toundra: return 2;
    }
    return 999;
}

void AjouterOpenList(Noeux* Noeux) {
    int i = OpenListCompteur;
    while (i >0 && OpenList[i-1]->f > Noeux->f) { // Insertion du noeux dans la OpenList en fonction de son coût f
        OpenList[i] = OpenList[i-1];
        i--;
    }
    OpenList[i] = Noeux;
    OpenListCompteur++;
}

void ExploVoisins(Map* map, Noeux* noeux, int Xvoulue, int Yvoulue) {
    int voisins[6][2];
    get_voisin(noeux->x, noeux->y, voisins); // Récupère les voisins du noeux actuel
    for (int i = 0; i <6; i++) { 
        int x = voisins[i][0]; 
        int y = voisins[i][1];
        if (DeplacementValide(map, x, y) && ClosedList[x][y] == 0) {
            Noeux* voisinNoeux = (Noeux*)malloc(sizeof(Noeux)); // Crée un noeux pour le voisin
            voisinNoeux->x = x;
            voisinNoeux->y = y;
            voisinNoeux->g = noeux->g + CoutTerrain(map->TypeDeTerrain[x][y]); // Coût g du voisin
            voisinNoeux->h = distanceHexa(x, y, Xvoulue, Yvoulue); // Coût h du voisin
            voisinNoeux->f = voisinNoeux->g + voisinNoeux->h; // Coût f du voisin
            voisinNoeux->parent = noeux; // Le parent du voisin est le noeux

            AjouterOpenList(voisinNoeux); // Ajoute le voisin à la OpenList
        }   // Si le voisin est valide, calcule les coûts g, h et f pour ce voisin

        }
    }


Noeux* MinOpenList() {
    if (OpenListCompteur == 0) {
        return NULL; // Si la OpenList est vide, retourne NULL
    }
    Noeux* minNoeux = OpenList[0]; // Le noeux avec le coût f minimum est le premier de la liste
    for (int i = 1; i < OpenListCompteur; i++) {
        if (OpenList[i]->f < minNoeux->f) { // Si on trouve un noeux avec un coût f plus petit, on le met à jour
            minNoeux = OpenList[i];
        }
    }
    return minNoeux; // Retourne le noeux avec le coût f minimum
}


Noeux* AStar(Map* map, int xStart, int yStart, int xVoulue, int yVoulue) {

    for (int i=0; i<Hauteur; i++) {
        for (int j=0; j<Largeur; j++) {
            ClosedList[i][j] = 0;
        }
    }
    Noeux* startNoeux = (Noeux*)malloc(sizeof(Noeux)); // Crée le noeux de départ
    startNoeux->x = xStart;
    startNoeux->y = yStart;
    startNoeux->g = 0; // Coût g du noeux de départ est 0
    startNoeux->h = distanceHexa(xStart, yStart, xVoulue, yVoulue); // Coût h du noeux de départ
    startNoeux->f = startNoeux->g + startNoeux->h; // Coût f du noeux de départ
    startNoeux->parent = NULL; // Le noeux de départ n'a pas de parent

    

    AjouterOpenList(startNoeux); // Ajoute le noeux de départ à la OpenList

    while (OpenListCompteur > 0) { // Tant que la OpenList n'est pas vide
        Noeux* currentNoeux = MinOpenList(); // Récupère le noeux avec le coût f minimum
        if (currentNoeux->x == xVoulue && currentNoeux->y == yVoulue) { // Si on a atteint la destination, retourne le chemin
            return currentNoeux;
        }
        ClosedList[currentNoeux->x][currentNoeux->y] = 1; // Ajoute le noeux actuel à la closed list
        ExploVoisins(map, currentNoeux, xVoulue, yVoulue); // Exploite les voisins du noeux actuel
    }
    return NULL; // Si la OpenList est vide et qu'on n'a pas atteint la destination, retourne NULL
}


void AfficherChemin(Noeux* noeux) {
    if (noeux == NULL) {
        printf("Aucun chemin trouvé.\n");
        return;
    }
    printf("Chemin trouvé :\n");
    while (noeux != NULL) { // Affiche le chemin en remontant les parents des noeux
        printf("(%d, %d) -> ", noeux->x, noeux->y);
        noeux = noeux->parent;
    }
    printf("Destination atteinte.\n");
}

int Chemin[Hauteur][Largeur] = {0}; // 1 = case du chemin, 0 = autre

void MarquerChemin(Noeux* goal) {
    while(goal != NULL) {
        Chemin[goal->x][goal->y] = 1; // marque la case
        goal = goal->parent;
    }
}

void PrintMapChemin(Map* map) {
    for(int i=0; i<Hauteur; i++) {
        // Décalage pour la grille hexagonale (optionnel)
        if(i%2==1) printf(" ");
        for(int j=0; j<Largeur; j++) {
            if(Chemin[i][j]) {
                printf("X "); // X = chemin
            } else {
                switch(map->TypeDeTerrain[i][j]) {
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