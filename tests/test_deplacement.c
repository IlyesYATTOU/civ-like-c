#include "../src/game/deplacement.h"
#include "../src/game/map.h"
#include <signal.h>
#include "../src/ressources/snow.h"

#include <stdlib.h>
#include <stdio.h>

describe(Deplacement) {

    Map* map;

    before_each() {

        map = calloc(1, sizeof(Map));

        for (int y = 0; y < Hauteur; y++) {
            for (int x = 0; x < Largeur; x++) {

                map->cases[y][x].TypeDeTerrain = Plaine;
                map->cases[y][x].unit = NULL;
                map->cases[y][x].ville = NULL;
            }
        }
    }

    after_each() {
        free(map);
    }

    it("valide les déplacements simples") {

        assert(DeplacementValide(map, 0, 0, 0, 0) == 1,
            "Le déplacement vers (0,0) doit être valide");

        assert(DeplacementValide(map, -1, 0, -1, 0) == 0,
            "Le déplacement vers (-1,0) doit être invalide");

        assert(DeplacementValide(map, 0, -1, 0, -1) == 0,
            "Le déplacement vers (0,-1) doit être invalide");

        assert(DeplacementValide(map, Largeur, 0, Largeur, 0) == 0,
            "Le déplacement hors largeur doit être invalide");

        assert(DeplacementValide(map, 0, Hauteur, 0, Hauteur) == 0,
            "Le déplacement hors hauteur doit être invalide");
    }

    it("récupère correctement les voisins") {

        int voisins[6][2];

        GetVoisins(0, 0, voisins);

        int trouveDroite = 0;
        int trouveGauche = 0;
        int trouveHaut = 0;
        int trouveBas = 0;

        for (int i = 0; i < 6; i++) {

            if (voisins[i][0] == 1 && voisins[i][1] == 0)
                trouveDroite = 1;

            if (voisins[i][0] == -1 && voisins[i][1] == 0)
                trouveGauche = 1;

            if (voisins[i][0] == 0 && voisins[i][1] == -1)
                trouveHaut = 1;

            if (voisins[i][0] == 0 && voisins[i][1] == 1)
                trouveBas = 1;
        }

        assert(trouveDroite, "Voisin droite manquant");
        assert(trouveGauche, "Voisin gauche manquant");
        assert(trouveHaut, "Voisin haut manquant");
        assert(trouveBas, "Voisin bas manquant");
    }

    it("ajoute correctement dans la open list") {

        OpenListCompteur = 0;

        Noeux* noeud1 = &Nodes[0][0];
        noeud1->f = 5;

        AjouterOpenList(noeud1);

        asserteq_int(OpenListCompteur, 1,
            "La open list doit contenir 1 élément");

        asserteq_ptr(OpenList[0], noeud1,
            "Le premier noeud doit être noeud1");

        Noeux* noeud2 = &Nodes[0][1];
        noeud2->f = 3;

        AjouterOpenList(noeud2);

        asserteq_int(OpenListCompteur, 2,
            "La open list doit contenir 2 éléments");

        asserteq_ptr(OpenList[0], noeud2,
            "Le noeud avec le plus petit coût doit être devant");
    }

    it("trouve un chemin simple avec AStar") {

        Noeux* chemin = AStar(map, 0, 0, 2, 2, 50, 1);

        assert(chemin != NULL,
            "A* doit trouver un chemin");

        asserteq_int(chemin->x, 2,
            "Le chemin doit finir en x=2");

        asserteq_int(chemin->y, 2,
            "Le chemin doit finir en y=2");
    }

    it("évite les montagnes coûteuses") {

        map->cases[1][1].TypeDeTerrain = Montagne;

        Noeux* chemin = AStar(map, 0, 0, 2, 2, 50, 1);

        assert(chemin != NULL,
            "A* doit trouver un chemin");

        int passeParMontagne = 0;

        Noeux* courant = chemin;

        while (courant != NULL) {

            if (courant->x == 1 && courant->y == 1) {
                passeParMontagne = 1;
            }

            courant = courant->parent;
        }

        assert(!passeParMontagne,
            "Le chemin ne doit pas passer par la montagne");
    }

    it("minimise le coût total de déplacement") {

        map->cases[0][1].TypeDeTerrain = Montagne;
        map->cases[0][2].TypeDeTerrain = Montagne;

        Noeux* chemin = AStar(map, 0, 0, 0, 3, 50, 1);

        assert(chemin != NULL,
            "A* doit trouver un chemin");

        int cout = 0;

        Noeux* courant = chemin;

        while (courant != NULL && courant->parent != NULL) {

            cout += CoutTerrain(
                map->cases[courant->y][courant->x].TypeDeTerrain
            );

            courant = courant->parent;
        }

        int coutDirect =
            CoutTerrain(map->cases[0][1].TypeDeTerrain) +
            CoutTerrain(map->cases[0][2].TypeDeTerrain) +
            CoutTerrain(map->cases[0][3].TypeDeTerrain);

        assert(cout < coutDirect,
            "Le chemin doit minimiser les PM");
    }

    it("respecte les points de mouvement maximum") {

        Noeux* chemin = AStar(map, 0, 0, 10, 10, 2, 1);

        asserteq_ptr(chemin, NULL,
            "A* ne doit pas trouver un chemin hors PM");
    }

    it("retourne les cases accessibles") {

        CaseAccessible list[Hauteur * Largeur];

        int nb = GetAccessibleCases(
            map,
            0,
            0,
            2,
            list
        );

        assert(nb > 0,
            "Des cases doivent être accessibles");

        int trouve = 0;

        for (int i = 0; i < nb; i++) {

            if (list[i].x == 1 && list[i].y == 0) {
                trouve = 1;
            }
        }

        assert(trouve,
            "La case (1,0) doit être accessible");
    }

    it("ne traverse pas l'eau") {

        map->cases[0][1].TypeDeTerrain = Eau;

        Noeux* chemin = AStar(map, 0, 0, 2, 0, 50, 1);

        assert(chemin != NULL,
            "A* doit contourner l'eau");

        Noeux* courant = chemin;

        int passeParEau = 0;

        while (courant != NULL) {

            if (courant->x == 1 && courant->y == 0) {
                passeParEau = 1;
            }

            courant = courant->parent;
        }

        assert(!passeParEau,
            "Le chemin ne doit pas traverser l'eau");
    }
}

snow_main();