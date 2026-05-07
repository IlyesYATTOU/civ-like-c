<<<<<<< HEAD
=======
<<<<<<< HEAD
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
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
    Vecteur* vect4 = generate_normal_vector();
    printf("Vecteur aléatoire: ");
    print_vector(vect1);

}

int main(){
    Test("Lancement des tests sur la map.\n");
    test_on_vecteur();
    TestOK("Fin des tests sur la map.\n");
    return 0;
}
<<<<<<< HEAD
=======
=======
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "../src/game/map.h"

#define Test(x) fprintf(stderr,"\x1b[36m" x "\033[0m")
#define TestOK(x) fprintf(stderr, "\033[32m" x "\033[0m")


int double_to_gray(double v) {
    if (v < -1) v = -1;
    if (v > 1) v = 1;
    return (int)((v + 1.0) * 0.5 * 255);
}

void print_double_matrix(double** mat, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int gray = double_to_gray(mat[i][j]);

            int color = 232 + (gray * 23 / 255);

            printf("\x1b[48;5;%dm  ", color);
        }
        printf("\x1b[0m\n");
    }
}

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
    printf("\n");
    printf("Vecteur 2: ");
    print_vector(vect2);
    printf("\n");
    printf("Vecteur 3: ");
    print_vector(vect3);
    printf("\n");

    Test("Génère un vecteur normal aléatoire\n");
    Vecteur* vect4 = generate_normal_vector();
    printf("Vecteur aléatoire: ");
    print_vector(vect4);
    printf("\n");

    destroy_vecteur(vect1);
    destroy_vecteur(vect2);
    destroy_vecteur(vect3);
    destroy_vecteur(vect4);
    TestOK("Tests sur les vecteurs OK\n");

    Test("Génère un tableau de vecteurs aléatoires 3x3\n");

    Vecteur*** array_test = generate_random_array(3, 3);
    print_Vecteur_2Darray(array_test, 3, 3);
    TestOK("Génération OK\n");

    Test("Détruit un tableau de vecteurs\n");
    destroy_vector_array(array_test, 3, 3);
    TestOK("Destruction OK\n");

}

void test_on_generation(void)
{
    Test("Génération d'un bruit de perlin 10x10, paramètre=5\n");
    double** perlin_test = generate_perlin_noise(20, 60, 60);

    print_double_matrix(perlin_test, 60, 60);
    TestOK("Bruit de perlin généré\n");

    Test("Destruction d'un bruit de perlin\n");

    destroy_double_array(perlin_test, 60);

    TestOK("Bruit de perlin détruit\n");

    Test("Génération de la map\n");

    Map *test = malloc(sizeof(Map));
    generate_map(test, 1);

    print_map(test);
    TestOK("Map générée\n");


    Test("Destruction de la map\n");
    free(test);

    TestOK("Map détruite\n");
}

int main(){
    srand(1);
    Test("Lancement des tests sur la map.\n");
    test_on_vecteur();
    test_on_generation();
    TestOK("Fin des tests sur la map.\n");
    return 0;
}
>>>>>>> main
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
