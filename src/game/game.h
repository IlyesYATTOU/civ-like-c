#ifndef GAME_H
#define GAME_H
#include "../ressources/list.h"
#include "technologies.h"
#include "map.h"
#include <stdbool.h>


typedef struct Map Map;

typedef enum UnitType {
    COLON,
    GUERRIER,
    NB_UNIT_TYPES // Utile pour connaitre le nombre total d'unités
} UnitType;


typedef enum _Type_Batiment {
    Batiment_Gren,
    Batiment_Atelier,
    Batiment_Biblioteque,
    Batiment_Marche,
    Batiment_Caserne,
    Batiment_Muraille
} Type_Batiment;

/** @brief Représente un bâtiment dans la ville 
 * @param type le type de bâtiment
 * @param cout le coût de construction du bâtiment en production
 * @param entretien le coût d'entretien du bâtiment en or par tour
*/
typedef struct Batiment{
    Type_Batiment type;
    int cout;
    int entretien;
}Batiment;

typedef enum _Projet_type {
    Projet_Grenier,
    Projet_Atelier,
    Projet_Biblioteque,
    Projet_Marche,
    Projet_Caserne,
    Projet_Muraille,
    Projet_Colon,
    Projet_Guerrier
} Projet_type;


typedef struct Projet {
    Projet_type type;
    int cout;
    int entretien;
} Projet;


typedef struct _Batiments {
    bool caserne;
    bool grenier;
    bool atelier;
    bool biblioteque;
    bool marche;
    bool muraille;
} Batiments;

/** @brief Représente une ville dans le jeu
 * @param food_tour la quantité de nourriture produite par la ville à chaque tour
 * @param food_total la quantité totale de nourriture stockée dans la ville
 * @param population la population actuelle de la ville
 * @param production_tour la quantité de production produite par la ville à chaque tour
 * @param science_tour la quantité de science produite par la ville à chaque tour
 * @param or_tour la quantité d'or produite par la ville à chaque tour
 * @param entretien le coût d'entretien total de la ville en or par tour, calculé en fonction des bâtiments et projets en cours
 * @param id un identifiant unique pour chaque ville, utilisé pour déterminer quelle ville est plus ancienne que l'autre
 * @param hp les points de vie de la ville
 * @param defense les points de défense de la ville, utilisés pour calculer les dégâts subis lors d'une attaque
 * @param x l'abscisse x du centre de la ville sur la carte
 * @param y l'ordonnée y du centre de la ville sur la carte
 * @param size la taille actuelle de la ville, déterminée par sa population et utilisée pour calculer les cases qui lui appartiennent
 * @param is_attacked un booléen indiquant si la ville a été attaquée pendant le tour en cours, utilisé pour appliquer une pénalité de production en cas d'attaque
 * @param forest nombre de cases forestières présentes dans la ville, utilisées pour calculer la production de nourriture de la ville si la chasse est débloquée
 * @param batiments une structure contenant des booléens indiquant quels bâtiments sont présents dans la ville
 * @param projet projet en cours de construction dans la ville, s'il y en a un
*/
typedef struct Ville{
    int food_tour;
    int food_total;
    int population;
    int production_tour;
    int production;
    int science_tour;
    int or_tour;
    int entretien;
    int id;
    int hp;
    int defense;
    int x;
    int y;
    int size;
    int forest;
    bool is_attacked;
    Batiments* batiments;
    Projet* projet;
} Ville;

/** @brief Représente une unité dans le jeu
 * @param type le type de l'unité
 * @param x l'abscisse x de l'unité sur la carte
 * @param y l'ordonnée y de l'unité sur la carte
 * @param id un identifiant unique pour chaque unité
 * @param name le nom de l'unité, utilisé pour l'affichage
 * @param hp les points de vie de l'unité
 * @param attack les points d'attaque de l'unité, utilisés pour calculer les dégâts infligés lors d'une attaque
 * @param defense les points de défense de l'unité, utilisés pour calculer les dégâtssubis lors d'une attaque
 * @param ally un entier indiquant si l'unité est alliée (1) ou ennemie (0), utilisé pour déterminer les interactions avec les autres unités et les villes
 * @param pm les points de mouvement actuels de l'unité, utilisés pour déterminer combien de cases l'unité peut encore se déplacer pendant le tour en cours
 * @param pm_max les points de mouvement maximum de l'unité, utilisés pour réinitial
*/
typedef struct Unit{
    UnitType type;
    int x; // Position x de l'unité sur la carte
    int y; // Position y de l'unité sur la carte
    int id;
    char name[32];
    int hp;
    int attack;
    int defense;
    int ally; 
    int pm;
    int pm_max;
} Unit;

/** @brief Représente le jeu lui-même, contenant les informations globales sur l'état du jeu
 * @param tour le numéro du tour actuel
 * @param status le statut du jeu (0 pour en cours, 1 pour victoire, 2 pour défaite)
 * @param nb_ville le nombre de villes actuellement dans le jeu
 * @param science_totale la quantité totale de science produite par toutes les villes du joueur
 * @param or_total la quantité totale d'or produite par toutes les villes du joueur
 * @param units un tableau 2D représentant les unités présentes sur la carte, où chaque case peut contenir un pointeur vers une unité ou être NULL si aucune unité n'est présente
 * @param villes une liste chaînée contenant des pointeurs vers toutes les villes actuellement dans le jeu
*/
typedef struct Game {
    int tour; //numero du tour
    int status; //0: en cours, 1: victoire, 2: defaite
    int nb_ville;
    int nb_units;
    int science_totale;
    int or_total;
    List* units;
    List* villes;
    int nb_unit;
    int *tech_progress; 
    Tech* current_tech;
    int nb_camp_rase; // Nombre de camps barbares rasés;
    int nb_camp_en_vie;
    int nb_barbares_en_vie;
    int tours_villes;
    int tours_prod_nulle;
} Game; 

void game_init(Game* game);
void game_next_turn(Game* game, Map* map);
void game_end(Game* game);
void update_or(Game *game);
void update_population(Game *game);
void update_science(Game *game);

/** @brief Calcule le score du joueur
 * @param game le jeu
 * @return le score du joueur
 */
int score(Game* game);

extern int max_turn;
extern int max_barbarians;

#endif
