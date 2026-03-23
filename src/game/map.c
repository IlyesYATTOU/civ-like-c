#include "map.h"
#include <stdio.h>
#include <time.h>

void generate_map(Map *map) {
    for (int y = 0; y < Hauteur; y++) {
        for (int x = 0; x < Largeur; x++) {
            map->TypeDeTerrain[y][x] = Plaine;
            int random = rand() % 100;
            if (random > 0) {
                map->TypeDeTerrain[y][x] = Plaine; // a repeter avec des multiplicateurs etc (il faudras prendre en compte le fait que ce soit des biomes et donc pas de l'aleatoire pure)
            }
            map->Ressources[y][x] = Ble;
            map->Unites[y][x] = 0;
            map->Villes[y][x] = 0;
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

