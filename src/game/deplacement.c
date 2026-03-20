#include "./map.h"
#include "./game.h"
#include "./deplacement.h"
#include <stdlib.h>
#include <stdio.h>

Noeux* OpenList[Hauteur*Largeur]; // définition réelle
int OpenListCompteur = 0;         // initialisation ici seulement
int ClosedList[Hauteur][Largeur]; // 0 si pas dans la closed list, 1 sinon
int GScore[Hauteur][Largeur]; // GScore[x][y] = coût du chemin le moins cher trouvé jusqu'à présent pour atteindre (x,y)

int distanceHexa(int x1, int y1, int x2, int y2) {
    // Conversion offset (even-r) -> cube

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

int DeplacementValide(Map* map, int x, int y) { // Vérifie si les coordonnées sont valides

    if (x < 0 || x >= Hauteur || y < 0 || y >= Largeur) {
        return 0;
    }
    if (map->TypeDeTerrain[x][y] == Eau) {
        return 0; // pour l'instant on a pas les bateaux (il nous faut la technologie associee)
    }
    return 1;
}

void GetVoisins(int x, int y, int voisin[6][2]) {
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
        case Desert: return 1;
        case Toundra: return 1;    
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
    GetVoisins(noeux->x, noeux->y, voisins);

    for (int i = 0; i < 6; i++) {
        int x = voisins[i][0];
        int y = voisins[i][1];

        if (!DeplacementValide(map, x, y)) continue;

        int tentative_g = noeux->g + CoutTerrain(map->TypeDeTerrain[x][y]);

        if (tentative_g < GScore[x][y]) {
            GScore[x][y] = tentative_g;

            // Vérifier si déjà dans OpenList
            int index = -1;
            for (int j = 0; j < OpenListCompteur; j++) {
                if (OpenList[j]->x == x && OpenList[j]->y == y) {
                    index = j;
                    break;
                }
            }

            if (index != -1) {
                // Mise à jour du noeud existant
                OpenList[index]->g = tentative_g;
                OpenList[index]->h = distanceHexa(x, y, Xvoulue, Yvoulue);
                OpenList[index]->f = OpenList[index]->g + OpenList[index]->h;
                OpenList[index]->parent = noeux;
            } else {
                // Nouveau noeud
                Noeux* voisinNoeux = malloc(sizeof(Noeux));
                voisinNoeux->x = x;
                voisinNoeux->y = y;
                voisinNoeux->g = tentative_g;
                voisinNoeux->h = distanceHexa(x, y, Xvoulue, Yvoulue);
                voisinNoeux->f = voisinNoeux->g + voisinNoeux->h;
                voisinNoeux->parent = noeux;

                AjouterOpenList(voisinNoeux);
            }
        }
    }
}
Noeux* MinOpenList() {
    if (OpenListCompteur == 0) return NULL;

    Noeux* minNoeux = OpenList[0];

    for (int i = 1; i < OpenListCompteur; i++) {
        OpenList[i - 1] = OpenList[i];
    }

    OpenListCompteur--;
    OpenList[OpenListCompteur] = NULL; // important

    return minNoeux;
}


Noeux* AStar(Map* map, int xStart, int yStart, int xVoulue, int yVoulue) {
    OpenListCompteur = 0;
    for (int i=0; i<Hauteur; i++) {
        for (int j=0; j<Largeur; j++) {
            ClosedList[i][j] = 0;
            GScore[i][j] = 999999;
        }
    }
    
    // Créer le nœud de départ
    Noeux* startNoeux = (Noeux*)malloc(sizeof(Noeux));
    startNoeux->x = xStart;
    startNoeux->y = yStart;
    startNoeux->g = 0;
    startNoeux->h = distanceHexa(xStart, yStart, xVoulue, yVoulue);
    startNoeux->f = startNoeux->g + startNoeux->h;
    startNoeux->parent = NULL;

    GScore[xStart][yStart] = 0;
    AjouterOpenList(startNoeux);

    while (OpenListCompteur > 0) {
        Noeux* currentNoeux = MinOpenList();
        
        // Si ce nœud a un g-score pire que le meilleur trouvé, l'ignorer (doublon)
        if (currentNoeux->g > GScore[currentNoeux->x][currentNoeux->y]) {
            free(currentNoeux);
            continue;
        }
        
        // Si ce nœud est déjà dans la closed list, l'ignorer
        if (ClosedList[currentNoeux->x][currentNoeux->y]) {
            free(currentNoeux);
            continue;
        }
        
        // Vérifier si c'est la destination
        if (currentNoeux->x == xVoulue && currentNoeux->y == yVoulue) {
            return currentNoeux;
        }
        
        // Marquer comme explorée
        ClosedList[currentNoeux->x][currentNoeux->y] = 1;
        
        // Explorer les voisins
        ExploVoisins(map, currentNoeux, xVoulue, yVoulue);
    }
    
    return NULL;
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