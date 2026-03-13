#include "game/deplacement.h"
#include "game/map.h"
#include "game/game.h"
#include <stdlib.h>
#include <assert.h>
#include <stdio.h>

#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define YELLOW  "\x1b[33m"
#define RESET   "\x1b[0m"
#define LIGHTGREEN "\x1b[92m"

void TestDistanceHexa() {
    fprintf(stderr,YELLOW "Je teste la distance hexagonale\n" RESET);
    assert(distanceHexa(0, 0, 1, 1) == 2 && "Distance hexagonale entre (0,0) et (1,1) doit être 2");
    assert(distanceHexa(0, 0, 2, 2) == 4 && "Distance hexagonale entre (0,0) et (2,2) doit être 4");
    assert(distanceHexa(0, 0, 3, 3) == 6 && "Distance hexagonale entre (0,0) et (3,3) doit être 6");
    assert(distanceHexa(1, 1, 2, 2) == 2 && "Distance hexagonale entre (1,1) et (2,2) doit être 2");
    assert(distanceHexa(1, 1, 3, 3) == 4 && "Distance hexagonale entre (1,1) et (3,3) doit être 4");
    assert(distanceHexa(2, 2, 3, 3) == 2 && "Distance hexagonale entre (2,2) et (3,3) doit être 2");
    fprintf(stderr,GREEN "Distance hexagonale ok\n" RESET);
}

void TestDeplacementValide() {
    fprintf(stderr,YELLOW "Je teste la validité du déplacement\n" RESET);
    Map* map = malloc(sizeof(Map));
    assert(DeplacementValide(map, 0, 0) == 1 && "Le déplacement vers (0,0) doit être valide");
    assert(DeplacementValide(map, -1, 0) == 0 && "Le déplacement vers (-1,0) doit être invalide");
    assert(DeplacementValide(map, 0, -1) == 0 && "Le déplacement vers (0,-1) doit être invalide");
    assert(DeplacementValide(map, Hauteur, 0) == 0 && "Le déplacement vers (Hauteur,0) doit être invalide");
    assert(DeplacementValide(map, 0, Largeur) == 0 && "Le déplacement vers (0,Largeur) doit être invalide");
    fprintf(stderr,GREEN "Validité du déplacement ok!!\n" RESET);
    free(map);
}

void TestGetVoisins() {
    fprintf(stderr,YELLOW "Je teste la récupération des voisins\n" RESET);
    Map* map = malloc(sizeof(Map));
    int voisins[6][2];
    GetVoisins(0, 0, voisins); // Récupère les voisins de (0,0)
    assert(voisins[0][0] == -1 && voisins[0][1] == 0 && "Le voisin 1 de (0,0) doit être (-1,0)");
    assert(voisins[1][0] == -1 && voisins[1][1] == 1 && "Le voisin 2 de (0,0) doit être (-1,1)");
    assert(voisins[2][0] == 0 && voisins[2][1] == 1 && "Le voisin 3 de (0,0) doit être (0,1)");
    assert(voisins[3][0] == 1 && voisins[3][1] == 0 && "Le voisin 4 de (0,0) doit être (1,0)");
    assert(voisins[4][0] == 1 && voisins[4][1] == -1 && "Le voisin 5 de (0,0) doit être (1,-1)");
    assert(voisins[5][0] == 0 && voisins[5][1] == -1 && "Le voisin 6 de (0,0) doit être (0,-1)");
    fprintf(stderr,GREEN "Récupération des voisins ok!!\n" RESET);
    free(map);
}

void TestAjouterOpenList() {
    fprintf(stderr,YELLOW "Je teste l'ajout à la OpenList\n" RESET);
    Noeux* noeux1 = (Noeux*)malloc(sizeof(Noeux));
    noeux1->f = 5;
    AjouterOpenList(noeux1);
    assert(OpenListCompteur == 1 && "La OpenList doit contenir 1 élément après l'ajout du premier noeux");
    assert(OpenList[0] == noeux1 && "Le premier noeux de la OpenList doit être le noeux ajouté");
    
    Noeux* noeux2 = (Noeux*)malloc(sizeof(Noeux));
    noeux2->f = 3;
    AjouterOpenList(noeux2);
    assert(OpenListCompteur == 2 && "La OpenList doit contenir 2 éléments après l'ajout du deuxième noeux");
    assert(OpenList[0] == noeux2 && "Le premier noeux de la OpenList doit être le noeux avec le coût f le plus bas");
    
    Noeux* noeux3 = (Noeux*)malloc(sizeof(Noeux));
    noeux3->f = 4;
    AjouterOpenList(noeux3);
    assert(OpenListCompteur == 3 && "La OpenList doit contenir 3 éléments après l'ajout du troisième noeux");
    assert(OpenList[0] == noeux2 && "Le premier noeux de la OpenList doit être le noeux avec le coût f le plus bas");
    
    fprintf(stderr,GREEN "Ajout à la OpenList ok!!\n" RESET);
    
    free(noeux1);
    free(noeux2);
    free(noeux3);
}

int main() {
    TestDistanceHexa();
    TestDeplacementValide();
    TestGetVoisins();
    TestAjouterOpenList();

    fprintf(stderr,LIGHTGREEN "Tous les tests sont passés !!!\n" RESET);
    return 0;
}