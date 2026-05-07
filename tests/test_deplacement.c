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


void TestDeplacementValide() {
    fprintf(stderr,YELLOW "Je teste la validité du déplacement\n" RESET);
    Map* map = malloc(sizeof(Map));
    for (int i = 0; i < Hauteur; i++) {
        for (int j = 0; j < Largeur; j++) {
            map->TypeDeTerrain[i][j] = Plaine;
            map->Ressources[i][j] = 0;
            map->Unites[i][j] = -1;
            map->Villes[i][j] = -1;
        }
    }
    assert(DeplacementValide(map, 0, 0) == 1 && "Le déplacement vers (0,0) doit être valide");
    assert(DeplacementValide(map, -1, 0) == 0 && "Le déplacement vers (-1,0) doit être invalide");
    assert(DeplacementValide(map, 0, -1) == 0 && "Le déplacement vers (0,-1) doit être invalide");
    assert(DeplacementValide(map, Hauteur, 0) == 0 && "Le déplacement vers (Hauteur,0) doit être invalide");
    assert(DeplacementValide(map, 0, Largeur) == 0 && "Le déplacement vers (0,Largeur) doit être invalide");
    fprintf(stderr,GREEN "Validité du déplacement ok!!\n" RESET);
    free(map);
}

int contientVoisin(int voisins[6][2], int x, int y) {
    for (int i = 0; i < 6; i++) {
        if (voisins[i][0] == x && voisins[i][1] == y) {
            return 1;
        }
    }
    return 0;
 }

void TestGetVoisins() {
    fprintf(stderr,YELLOW "Je teste la récupération des voisins\n" RESET);

    int voisins[6][2];
    GetVoisins(0, 0, voisins);

    assert(contientVoisin(voisins, -1, 0));
    assert(contientVoisin(voisins, -1, -1));
    assert(contientVoisin(voisins, 0, 1));
    assert(contientVoisin(voisins, 1, 0));
    assert(contientVoisin(voisins, 0, -1));
    assert(contientVoisin(voisins, 1, -1));

    fprintf(stderr,GREEN "Récupération des voisins ok!!\n" RESET);
}

void TestAjouterOpenList() {
    fprintf(stderr,YELLOW "Je teste l'ajout à la OpenList\n" RESET);
    OpenListCompteur = 0;
    
    Noeux* noeux1 = &Nodes[0][0];
    noeux1->f = 5;
    AjouterOpenList(noeux1);
    assert(OpenListCompteur == 1 && "La OpenList doit contenir 1 élément après l'ajout du premier noeux");
    assert(OpenList[0] == noeux1 && "Le premier noeux de la OpenList doit être le noeux ajouté");
    
    Noeux* noeux2 = &Nodes[0][1];
    noeux2->f = 3;
    AjouterOpenList(noeux2);
    assert(OpenListCompteur == 2 && "La OpenList doit contenir 2 éléments après l'ajout du deuxième noeux");
    assert(OpenList[0] == noeux2 && "Le premier noeux de la OpenList doit être le noeux avec le coût f le plus bas");
    
    Noeux* noeux3 = &Nodes[0][2];
    noeux3->f = 4;
    AjouterOpenList(noeux3);
    assert(OpenListCompteur == 3 && "La OpenList doit contenir 3 éléments après l'ajout du troisième noeux");
    assert(OpenList[0] == noeux2 && "Le premier noeux de la OpenList doit être le noeux avec le coût f le plus bas");
    
    fprintf(stderr,GREEN "Ajout à la OpenList ok!!\n" RESET);
}

void TestAStar() {
    fprintf(stderr,YELLOW "Je teste l'algorithme A*\n" RESET);
    Map* map = malloc(sizeof(Map));
    // Initialisation de la carte pour le test
    for (int i = 0; i < Hauteur; i++) {
        for (int j = 0; j < Largeur; j++) {
            map->TypeDeTerrain[i][j] = Plaine; // Terrain normal
            map->Ressources[i][j] = 0; // Pas de ressources
            map->Unites[i][j] = -1; // Pas d'unités
            map->Villes[i][j] = -1; // Pas de villes
        }
    }
    // Test de l'algorithme A* pour trouver un chemin de (0,0) à (2,2)
    Noeux* chemin = AStar(map, 0, 0, 2, 2);
    
    assert(chemin != NULL && "L'algorithme A* doit trouver un chemin de (0,0) à (2,2)");
    assert(chemin->x == 2 && chemin->y == 2 && "Le chemin trouvé par l'algorithme A* doit mener à (2,2)");  

    fprintf(stderr,GREEN "Algorithme A* ok!!\n" RESET);
    free(map);
}
void TestChoixCoutTerrain() {
    fprintf(stderr, YELLOW "Test choix coût terrain\n" RESET);

    Map* map = malloc(sizeof(Map));

    for (int i = 0; i < Hauteur; i++) {
        for (int j = 0; j < Largeur; j++) {
            map->TypeDeTerrain[i][j] = Plaine;
            map->Ressources[i][j] = 0;
            map->Unites[i][j] = -1;
            map->Villes[i][j] = -1;
        }
    }

    // chemin direct mais cher
    map->TypeDeTerrain[1][1] = Montagne;

    Noeux* chemin = AStar(map, 0, 0, 2, 2);

    // vérifier qu'on évite la montagne si possible
    Noeux* tmp = chemin;
    int passeParMontagne = 0;

    while (tmp != NULL) {
        if (tmp->x == 1 && tmp->y == 1)
            passeParMontagne = 1;
        tmp = tmp->parent;
    }

    assert(passeParMontagne == 0 && "A* devrait éviter la montagne");

    fprintf(stderr, GREEN "Choix coût terrain OK\n" RESET);
    free(map);
}

int longueurChemin(Noeux* n) {
    int len = 0;
    while (n != NULL) {
        len++;
        n = n->parent;
    }
    return len - 1;
}

int passeParCase(Noeux* n, int x, int y) {
    while (n != NULL) {
        if (n->x == x && n->y == y) return 1;
        n = n->parent;
    }
    return 0;
}

int coutChemin(Noeux* n, Map* map) {
    int cout = 0;
    while (n != NULL && n->parent != NULL) {
        cout += CoutTerrain(map->TypeDeTerrain[n->x][n->y]);
        n = n->parent;
    }
    return cout;
}

void TestCoutMinimalMouvement() {
    fprintf(stderr, YELLOW "Test coût minimal de mouvement\n" RESET);

    Map* map = malloc(sizeof(Map));

    for (int i = 0; i < Hauteur; i++) {
        for (int j = 0; j < Largeur; j++) {
            map->TypeDeTerrain[i][j] = Plaine;
            map->Ressources[i][j] = 0;
            map->Unites[i][j] = -1;
            map->Villes[i][j] = -1;
        }
    }

    // Le trajet le plus court en cases passe par des montagnes coûteuses.
    map->TypeDeTerrain[0][1] = Montagne;
    map->TypeDeTerrain[0][2] = Montagne;

    Noeux* chemin = AStar(map, 0, 0, 0, 3);

    assert(chemin != NULL && "A* doit trouver un chemin");

    int cout = coutChemin(chemin, map);
    int coutDirect = CoutTerrain(map->TypeDeTerrain[0][1])
                   + CoutTerrain(map->TypeDeTerrain[0][2])
                   + CoutTerrain(map->TypeDeTerrain[0][3]);

    assert(cout < coutDirect && "A* doit minimiser les points de mouvement");
    assert(passeParCase(chemin, 0, 1) == 0 && "Le chemin optimal ne doit pas passer par (0,1)");
    assert(passeParCase(chemin, 0, 2) == 0 && "Le chemin optimal ne doit pas passer par (0,2)");

    fprintf(stderr, GREEN "Coût minimal de mouvement OK\n" RESET);
    free(map);
}


void TestPlusieursTrajetsSimples() {
    fprintf(stderr, YELLOW "Test plusieurs trajets simples\n" RESET);

    Map* map = malloc(sizeof(Map));

    for (int i = 0; i < Hauteur; i++) {
        for (int j = 0; j < Largeur; j++) {
            map->TypeDeTerrain[i][j] = Plaine;
            map->Ressources[i][j] = 0;
            map->Unites[i][j] = -1;
            map->Villes[i][j] = -1;
        }
    }

    int tests[][4] = {
        {0,0, 3,3},
        {2,2, 5,5},
        {0,5, 5,0},
        {3,1, 3,8}
    };

    for (int i = 0; i < 4; i++) {
        int x1 = tests[i][0];
        int y1 = tests[i][1];
        int x2 = tests[i][2];
        int y2 = tests[i][3];

        Noeux* chemin = AStar(map, x1, y1, x2, y2);

        assert(chemin != NULL);

        int len = longueurChemin(chemin);
        int dist = distanceHexa(x1, y1, x2, y2);

        assert(len == dist && "Chemin non optimal !");
    }

    fprintf(stderr, GREEN "Trajets simples OK\n" RESET);
    free(map);
}


void StressTest() {
    Map map;

    for (int i = 0; i < Hauteur; i++) {
        for (int j = 0; j < Largeur; j++) {
            map.TypeDeTerrain[i][j] = (rand() % 4 == 0) ? Eau : Plaine;
            map.Ressources[i][j] = 0;
            map.Unites[i][j] = -1;
            map.Villes[i][j] = -1;
        }
    }

    for (int i = 0; i < 20; i++) {
        int x1 = rand() % Hauteur;
        int y1 = rand() % Largeur;
        int x2 = rand() % Hauteur;
        int y2 = rand() % Largeur;

        Noeux* chemin = AStar(&map, x1, y1, x2, y2);

        if (!DeplacementValide(&map, x1, y1) || !DeplacementValide(&map, x2, y2)) {
            assert(chemin == NULL);
        }

        if (chemin != NULL) {
            assert(chemin->x == x2 && chemin->y == y2);
        }
    }

    printf("StressTest OK\n");
}


int main() {
    TestDeplacementValide();
    TestGetVoisins();
    TestAjouterOpenList();
    TestAStar();
    TestChoixCoutTerrain();
    TestCoutMinimalMouvement();
    TestPlusieursTrajetsSimples();
    StressTest();

    fprintf(stderr,LIGHTGREEN "Tous les tests sont passés !!!\n" RESET);
    return 0;
}
