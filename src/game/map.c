#include "map.h"
#include "game.h"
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

Vecteur* diff_vecteur(Vecteur* A, Vecteur* B)
{
    return create_vecteur(A->x - B->x, A->y - B->y);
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

void destroy_vector_array(Vecteur*** array, int hauteur, int largeur)
{
    for (int i = 0; i < hauteur; i++) 
    {
        for (int j = 0; j < largeur; j++)
        {
            free(array[i][j]);
        }
        free(array[i]);
    }
    free(array);
}

double smoothstep(double w) // Weird stuff used for Perlin noise
{
    if (w <= 0.0)
    { 
        return 0.0;
    }
     if (w >= 1.0)
     {
        return 1.0;
     }

     return w * w * (3.0 - 2.0 * w);
}

double interpolate(double a0, double a1, double w)
{
    return a0 + (a1 - a0) * smoothstep(w);
}



double** generate_perlin_noise(int seed, int distance_between_gradient, int width, int height)
{
    srand(seed);
    Vecteur*** array_grad = generate_random_array( (height/distance_between_gradient)+1, (width/distance_between_gradient)+1 );
    double** result = malloc(sizeof(double*) * height);
    for (int i = 0; i < height; i++) 
    {
        result[i] = malloc(sizeof(double) * width);
        for (int j = 0; j< width; j++)
        {
            double x = ((double)(j%distance_between_gradient))/distance_between_gradient;
            double y = ((double)(i%distance_between_gradient))/distance_between_gradient; // Je reconnais que c'est dégeulasse et sans doute overkill
            Vecteur* Position = create_vecteur(x, y);
            // On récupère les vecteurs associés aux 4 gradiants
            Vecteur* grad1 = array_grad[i/distance_between_gradient][j/distance_between_gradient]; // Haut gauche
            Vecteur* grad2 = array_grad[(i/distance_between_gradient)+1][(j/distance_between_gradient)]; // Bas gauche
            Vecteur* grad3 = array_grad[(i/distance_between_gradient)][(j/distance_between_gradient)+1]; // Haut droite
            Vecteur* grad4 = array_grad[(i/distance_between_gradient)+1][(j/distance_between_gradient)+1]; // Bas droite

            Vecteur* position1  = create_vecteur(0, 0);  
            Vecteur* position2  = create_vecteur(0, 1);     
            Vecteur* position3  = create_vecteur(1, 0);     
            Vecteur* position4  = create_vecteur(1, 1);     

            Vecteur* diff1 = diff_vecteur(Position, position1);
            free(position1);

            Vecteur* diff2 = diff_vecteur(Position, position2);
            free(position2);

            Vecteur* diff3 = diff_vecteur(Position, position3);
            free(position3);

            Vecteur* diff4 = diff_vecteur(Position, position4);
            free(position4);

            double scalaire1 = produit_scalaire(diff1, grad1);
            free(diff1);
            double scalaire2 = produit_scalaire(diff2, grad2);
            free(diff2);
            double scalaire3 = produit_scalaire(diff3, grad3);
            free(diff3);
            double scalaire4 = produit_scalaire(diff4, grad4);
            free(diff4);

            // Poids pour l'interpolation : x et y

            double interpolation1 = interpolate(scalaire1, scalaire3, x);
            double interpolation2 = interpolate(scalaire2, scalaire4, x);
            result[i][j] = interpolate(interpolation1, interpolation2, y);
        }

    }
    destroy_vector_array(array_grad, (height/distance_between_gradient)+1, (width/distance_between_gradient)+1);
    return result;
}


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

void destroy_map(Map* map) {
    struct Ville* freed_cities[Hauteur * Largeur];
    int freed_city_count = 0;

    for (int y = 0; y < Hauteur; y++) {
        for (int x = 0; x < Largeur; x++) {
            struct Ville* city = map->Villes[y][x];
            int already_freed = 0;

            for (int i = 0; i < freed_city_count; i++) {
                if (freed_cities[i] == city) {
                    already_freed = 1;
                    break;
                }
            }

            if (city != NULL && !already_freed) {
                freed_cities[freed_city_count++] = city;
                free(city->projet);
                free(city->batiments);
                free(city);
            }
            free(map->Unites[y][x]);
        }
    }
    free(map);
}
