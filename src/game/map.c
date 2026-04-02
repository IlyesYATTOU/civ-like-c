#include "map.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

Vecteur* create_vecteur(double x, double y)
{
    Vecteur* result = malloc(sizeof(Vecteur));
    result->x = x;
    result->y = y;
    return result;
}

void destroy_vecteur(Vecteur* A)
{
    free(A);
}

double produit_scalaire(Vecteur* A, Vecteur* B)
{
    return (A->x) * (B->x) + (A->y) * (B->y);
}

void normalise_vector(Vecteur* A)
{
    double x = A->x;
    double y = A->y;
    double norm = sqrt(x*x + y*y);
    if (norm != 0)
    {
        A->x = x/norm;
        A->y = y/norm;
    }
    else
    {
        A->x = 1;
        A->y = 0;
    }
}

void print_vector(Vecteur* A)
{
    printf("x -> %d | y -> %d\n", A->x, A->y);
}

Vecteur* generate_normal_vector()
{
    double x = (rand()*2 / RAND_MAX) - 1; // Aléatoire compris entre -1 et 1
    double y = (rand()*2 / RAND_MAX) - 1;
    Vecteur* result = create_vecteur(x, y);
    normalise_vector(result);
    return result;
}

Vecteur*** generate_random_array(int hauteur, int largeur) //TODO: Gérer les fuites de mémoire quand on va delete le tableau
{
    Vecteur*** result = malloc(sizeof(Vecteur**) * hauteur);

    for (int i = 0; i < hauteur; i++) 
    {
        result[i] = malloc(sizeof(Vecteur*) * largeur);

        for (int j = 0; j < largeur; j++)
        {
            result[i][j] = generate_normal_vector();
        }
    }

    return result;
}


/*double* generate_perlin(int seed)
{
    srand(seed);
}
*/

void generate_map(Map *map) {
    /* 
    
    TODO:
    - Générer plusieurs bruits de perlin (hauteur, température, humidité)
    - En déduire la map avec les biomes
    - Free les bruits de perlin

    */ 
    for (int y = 0; y < Hauteur; y++) {
        for (int x = 0; x < Largeur; x++) {
            int random = rand() % 100;
            if (random > 0) {
                map->TypeDeTerrain[y][x] = Plaine; // a repeter avec des multiplicateurs etc (il faudras prendre en compte le fait que ce soit des biomes et donc pas de l'aleatoire pure)
            }

        }
    }
}

//    Plaine,
//    Foret,
//    Montagne,
//    Eau,
//    Desert,
//    Toundra
void print_map(Map *map) {
    for (int y = 0; y < Hauteur; y++) {
        if(y%2==1) printf(" ");
        for (int x = 0; x < Largeur; x++) {
            Terrain t = map->TypeDeTerrain[y][x];
            if (t == Plaine) {
                printf(". ");
            }
            if (t == Foret) {
                printf("F ");
            }
            if (t == Montagne) {
                printf("^ ");
            }
            if (t == Eau) {
                printf("~ ");
           
            }
           if (t == Desert) {
                printf("D ");    
            }
            if (t == Toundra) {
                printf("T ");
           
            }
        }
        printf("\n");
    }
}

