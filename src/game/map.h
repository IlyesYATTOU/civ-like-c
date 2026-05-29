#ifndef MAP_H
#define MAP_H

#include <stdlib.h>
#include "game.h"
#define Hauteur 100
#define Largeur 100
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
    Aucune, // Ajout d'une ressource par défaut signifiant "vide"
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
    struct Camp* camp; //Pointeur vers le camp barbare (NULL si vide)
} Case;


typedef struct Map {
    Case cases[Hauteur][Largeur];
    int seed; // La seed utilisée pour générer la carte, utile pour la recréer à l'identique
    int hauteur;
    int largeur;
} Map;

extern int MapRuntimeHauteur;
extern int MapRuntimeLargeur;

static inline int map_effective_height(const Map* map)
{
    return (map != NULL && map->hauteur > 0) ? map->hauteur : Hauteur;
}

static inline int map_effective_width(const Map* map)
{
    return (map != NULL && map->largeur > 0) ? map->largeur : Largeur;
}

typedef struct Vecteur 
{
    double x;
    double y;
} Vecteur;

void print_map(Map* map);
void initmap(Map* map);
int init_map_size(Map* map, int hauteur, int largeur);
void free_map_contents(Map* map);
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

