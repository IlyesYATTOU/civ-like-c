#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "../src/game/map.h"

#define Test(x) fprintf(stderr,"\x1b[36m" x "\033[0m")
#define TestOK(x) fprintf(stderr, "\033[32m" x "\033[0m")


void f1(void){
    TestOK("Tech1 débloquée !\n");
}
void f2(void){
    return;
}


void test_on_vecteur(void){
    Test("Création d'un vecteur nul\n");
    Vecteur* vect1 = create_vecteur(0, 0);
    TestOK("OK\n");

    Test("Création de deux vecteurs non nul\n");
    Vecteur* vect2 = create_vecteur(10, 15);
    Vecteur* vect3 = create_vecteur(5, 10);
    TestOK("OK\n");

    Test("Vérification de leurs paramètres...\n");
    assert(vect1->x ==0 && vect1->y==0);
    assert(vect2->x == 10 && vect2->y == 15);
    assert(vect3->x == 5 && vect3->y == 10);
    TestOK("OK\n");

    Test("Test produit scalaire\n");

    assert(produit_scalaire(vect2, vect3) == 200);

    assert(produit_scalaire(vect1, vect2) == 0);

    TestOK("OK\n");

    Test("Normalise les vecteurs\n");
    normalise_vector(vect1);
    normalise_vector(vect2);
    normalise_vector(vect3);

    printf("Vecteur 1: ");
    print_vector(vect1);
    printf("Vecteur 2: ");
    print_vector(vect2);
    printf("Vecteur 3: ");
    print_vector(vect3);

    Test("Génère un vecteur normal aléatoire");
    printf("Vecteur aléatoire: ");
    print_vector(vect1);

    destroy_vecteur(vect1);
    destroy_vecteur(vect2);
    destroy_vecteur(vect3);

}

int main(){
    Test("Lancement des tests sur la map.\n");
    test_on_vecteur();
    TestOK("Fin des tests sur la map.\n");
    return 0;
}
