#ifndef MAP_H
#define MAP_H

#include <stdlib.h>
#include "game.h"
#define Hauteur 40
#define Largeur 40
#define PI 3.1415926535

struct Unit;
struct Ville;



typedef enum Terrain {
    Plaine,
    Foret,
    Montagne,
    Eau,
    Desert,
    Toundra
} Terrain; 

typedef enum Ressource {
    Ble,
    Fer,
    Epices,
    Specimens,
    Chevaux
} Ressource;

typedef struct Case {
    Terrain TypeDeTerrain;
    Ressource Ressources;
    struct Unit* unit;   // Pointeur vers l'unité présente (NULL si vide)
    struct Ville* ville; // Pointeur vers la ville présente (NULL si vide)
} Case;

typedef struct Map {
<<<<<<< HEAD
    Terrain TypeDeTerrain[Hauteur][Largeur];
    Ressource Ressources[Hauteur][Largeur];
    struct Unit* Unites[Hauteur][Largeur]; //Refère à l'id des unités
    struct Ville* Villes[Hauteur][Largeur]; //Réfère à l'id des villes (et camps barbares)
=======
    Case cases[Hauteur][Largeur];
>>>>>>> main
} Map;

typedef struct Vecteur 
{
    double x;
    double y;
} Vecteur;

void print_map(Map* map);
void print_double_2Darray(double** array, int hauteur, int largeur);
void print_Vecteur_2Darray(Vecteur*** array, int hauteur, int largeur);
int closest_to_k_divider(int n, float k);
int** get_circle(int n, int largeur);

// PROPRE A LA GENERATION DE MAP
double** generate_perlin_noise(int distance_between_gradient, int width, int height);
double interpolate(double a0, double a1, double w);
double smoothstep(double w);

void generate_map(Map *map, int seed);
Terrain select_biome(double altitude, double temperature, double humidite);


// PROPRE AUX VECTEURS
Vecteur* create_vecteur(double x, double y);
void destroy_vecteur(Vecteur* A);
Vecteur* diff_vecteur(Vecteur* A, Vecteur* B);
double produit_scalaire(Vecteur* A, Vecteur* B);
void normalise_vector(Vecteur* A);
Vecteur* generate_normal_vector(); // la seed de random est supposé déjà setup
void print_vector(Vecteur* A);

Vecteur*** generate_random_array(int hauteur, int largeur);
void destroy_vector_array(Vecteur*** array, int hauteur, int largeur);
void destroy_double_array(double** array, int hauteur);

void destroy_map(Map* map);

#endif
