#ifndef MAP_H
#define MAP_H

#include <stdlib.h>
#define Hauteur 10
#define Largeur 10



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

typedef struct Map {
    Terrain TypeDeTerrain[Hauteur][Largeur];
    Ressource Ressources[Hauteur][Largeur];
    int Unites[Hauteur][Largeur]; //Refère à l'id des unités
    int Villes[Hauteur][Largeur]; //Réfère à l'id des villes (et camps barbares)
} Map;

typedef struct Vecteur 
{
    double x;
    double y;
} Vecteur;

void generate_map(Map *map);
void print_map(Map* map);

Vecteur* create_vecteur(double x, double y);
void destroy_vecteur(Vecteur* A);
double produit_scalaire(Vecteur* A, Vecteur* B);


#endif
