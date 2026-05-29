#include "map.h"
#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int init_map_size(Map* map, int hauteur, int largeur)
{
    if (map == NULL) return 0;
    if (hauteur <= 0) hauteur = Hauteur;
    if (largeur <= 0) largeur = Largeur;
    if (hauteur > Hauteur) hauteur = Hauteur;
    if (largeur > Largeur) largeur = Largeur;

    map->hauteur = hauteur;
    map->largeur = largeur;
    MapRuntimeHauteur = hauteur;
    MapRuntimeLargeur = largeur;
    return 1;
}

int MapRuntimeHauteur = Hauteur;
int MapRuntimeLargeur = Largeur;

void free_map_contents(Map* map)
{
    if (map == NULL) return;
    map->hauteur = 0;
    map->largeur = 0;
}

void initmap(Map* map) {
    if (map == NULL) return;
    for (int y = 0; y < map->hauteur; y++) {
        for (int x = 0; x < map->largeur; x++) {
            map->cases[y][x].TypeDeTerrain = Plaine;
            map->cases[y][x].Ressources = Aucune;
            map->cases[y][x].unit = NULL;
            map->cases[y][x].ville = NULL;
            map->cases[y][x].camp = NULL;
        }
    }
}

void print_double_2Darray(double** array, int hauteur, int largeur)
{
    for (int i = 0; i < hauteur; i++)
    {
        printf("| ");
        for (int j = 0; j < largeur; j++)
        {
            printf("%f |", array[i][j]);
        }
        printf("\n");
    }
}

void print_Vecteur_2Darray(Vecteur*** array, int hauteur, int largeur)
{
    for (int i = 0; i < hauteur; i++)
    {
        printf("|| ");
        for (int j = 0; j < largeur; j++)
        {
            print_vector(array[i][j]);
            printf(" || ");
        }
        printf("\n");
    }
}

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
    printf("x -> %f | y -> %f", A->x, A->y);
}

Vecteur* generate_normal_vector()
{
    double x = ((double)rand()*2.0 / (double)(RAND_MAX)) - 1.0; // Aléatoire compris entre -1 et 1
    double y = ((double)rand()*2.0 / (double)RAND_MAX) - 1.0;
    Vecteur* result = create_vecteur(x, y);
    normalise_vector(result);
    return result;
}

Vecteur*** generate_random_array(int hauteur, int largeur) 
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

void destroy_double_array(double** array, int hauteur)
{
    for (int i = 0; i < hauteur; i++) 
    {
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

double** generate_perlin_noise(int distance_between_gradient, int width, int height)
{

    int grad_rows = (height / distance_between_gradient) + 2;
    int grad_cols = (width / distance_between_gradient) + 2;
    Vecteur*** array_grad = generate_random_array(grad_rows, grad_cols);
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
            result[i][j] = 2*interpolate(interpolation1, interpolation2, y);

            free(Position);
        }

    }
    destroy_vector_array(array_grad, grad_rows, grad_cols);
    return result;
}

Terrain select_biome(double altitude, double temperature, double humidite)
{
    if (altitude < -0.6)
    {
        return Eau;
    }
    else if (altitude > 0.65)
    {
        return Montagne;
    }
    else if (temperature < -0.35)
    {
        return Toundra;
    }
    else if (temperature > 0.15 && humidite < -0.1)
    {
        return Desert;
    }
    else if (humidite > 0.25)
    {
        return Foret;
    }
    else
    {
        return Plaine;
    }

}

int closest_to_k_divider(int n, float k)
{
    int m = (int)(n / k);
    if (m<=0) {
        m=1;
    }

    
    while (n%m!=0)
    {
        m+=1;
    }
    return m;
}

void generate_map(Map *map, int seed) {
    if (map == NULL) return;
    if (map->hauteur <= 0 || map->largeur <= 0) {
        if (!init_map_size(map, Hauteur, Largeur)) {
            return;
        }
    }
    srand(seed);
    initmap(map);
    map->seed = seed;
    int k = closest_to_k_divider(map->largeur, 4.5);
    double** altitude_array = generate_perlin_noise(k, map->largeur, map->hauteur);
    double** temperature_array = generate_perlin_noise(k, map->largeur, map->hauteur);
    double** humidite_array = generate_perlin_noise(k, map->largeur, map->hauteur);

    for (int y = 0; y < map->hauteur; y++) 
    {
        for (int x = 0; x < map->largeur; x++) 
        {
            map->cases[y][x].TypeDeTerrain = select_biome(altitude_array[y][x], temperature_array[y][x], humidite_array[y][x]);
            map->cases[y][x].Ressources = Aucune;
            map->cases[y][x].unit = NULL;
            map->cases[y][x].ville = NULL;
            map->cases[y][x].camp = NULL;
        }
    }

    destroy_double_array(altitude_array, map->hauteur);
    destroy_double_array(temperature_array, map->hauteur);
    destroy_double_array(humidite_array, map->hauteur);

}

void destroy_int_2Darray(int** array, int hauteur)
{
    for (int i = 0; i < hauteur; i++) 
    {
        free(array[i]);
    }
    free(array);
}

int** get_circle(int n, int largeur)
{
    int** result = malloc(sizeof(int*) * n);
    float center = (float)largeur/2.0;
    float angle = 0.0;
    float rayon = (float)largeur/2.0;
    for (int i = 0; i < n; i++)
    {
        result[i] = malloc(sizeof(int)*2);
        result[i][0] = (int) (cos(angle) * rayon + center);
        result[i][1] = (int) (sin(angle) * rayon + center);
        angle = angle + 2.0/n * PI;
    }
    return result;

}

// TODO: Remplacer par le boulot d'Ilyes
void print_map(Map *map) {
    if (map == NULL) return;
    for (int y = 0; y < map->hauteur; y++) {
        if (y % 2 == 1) printf(" "); // décalage hex-like

        for (int x = 0; x < map->largeur; x++) {
            Terrain t = map->cases[y][x].TypeDeTerrain;

            int color = 0;

            switch (t) {
                case Plaine:   color = 120; break; // vert clair
                case Foret:    color = 28;  break; // vert foncé
                case Montagne: color = 240; break; // gris
                case Eau:      color = 21;  break; // bleu
                case Desert:   color = 220; break; // jaune
                case Toundra:  color = 250; break; // blanc/gris clair
                default:       color = 0;   break; // noir fallback
            }

            // fond coloré + "  " pour faire un carré
            printf("\x1b[48;5;%dm  ", color);
        }

        printf("\x1b[0m\n"); // reset après chaque ligne
    }
}

void destroy_map(Map* map) {
    if (map == NULL) return;
    struct Ville* freed_cities[Hauteur * Largeur];
    int freed_city_count = 0;

    for (int y = 0; y < map->hauteur; y++) {
        for (int x = 0; x < map->largeur; x++) {
            struct Ville* city = map->cases[y][x].ville;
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
            /* Ne pas liberer les unités ici*/
        }
    }
}
