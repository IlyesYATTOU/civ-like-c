#ifndef BARBARES_H
#define BARBARES_H
#include "deplacement.h"
#include "unit.h"
#include "cities.h"

typedef struct Camp{
    int x;
    int y;
} Camp;

/**
 * @brief Vérifie s'il y a une ville autour d'une case donnée dans un rayon donné.
 * @param map La carte du jeu.
 * @param x La coordonnée x de la case à vérifier.
 * @param y La coordonnée y de la case à vérifier.
 * @param rayon Le rayon de recherche autour de la case (en nombre de cases). Si le rayon est -1, la fonction vérifie uniquement la case donnée.
 * @return 1 si une ville est trouvée dans le rayon spécifié, 0 sinon.
 * @author Eric Negro
 */
int is_city_around(Map* map, int x, int y, int rayon);

/** 
 * @brief Récupère toutes les cases libres de la carte.
 * @param map La carte du jeu.
 * @return Un tableau dynamique contenant les coordonnées de toutes les cases libres.
 * @author Eric Negro
 */
int** get_all_free_case(Map* map);

/**
 * @brief Libère la mémoire allouée pour le tableau de cases libres.
 * @param tabl Le tableau de cases libres à libérer.
 * @author Eric Negro
 */
void free_result_from_previous_function_lol(int** tabl);

/**
 * @brief Vérifie si une case est libre et prête à accueillir un camp barbare.
 * @param map La carte du jeu.
 * @param x La coordonnée x de la case à vérifier.
 * @param y La coordonnée y de la case à vérifier.
 * @return 1 si la case est libre, 0 sinon.
 * @author Eric Negro
 */
int is_free(Map* map, int x, int y);

/** 
 * @brief Crée un camp barbare à une position donnée.
 * @param x La coordonnée x de la case où créer le camp.
 * @param y La coordonnée y de la case où créer le camp.
 * @param map La carte du jeu.
 * @param game La structure du jeu.
 * @author Eric Negro
 */
void create_camp(int x, int y, Map* map, Game* game);

/**
 * @brief Détruit un camp barbare à une position donnée.
 * @param x La coordonnée x de la case où détruire le camp.
 * @param y La coordonnée y de la case où détruire le camp.
 * @param map La carte du jeu.
 * @param game La structure du jeu.
 * @author Eric Negro
 */
void destroy_camp(int x, int y, Map* map, Game* game);

/**
 * @brief Récupère une case libre aléatoire de la carte.
 * @param map La carte du jeu.
 * @return Un tableau contenant les coordonnées de la case libre aléatoire.
 * @author Eric Negro
 */
int* get_random_free_case(Map* map);

/** 
 * @brief Crée un camp barbare aléatoire sur la carte.
 * @param map La carte du jeu.
 * @param game La structure du jeu.
 * @author Eric Negro
 */
void create_random_camp(Map* map, Game* game);

/** 
 * @brief Initialise les camps barbares sur la carte au début du jeu.
 * @param map La carte du jeu.
 * @param N Le nombre de camps barbares à créer.
 * @param game La structure du jeu.
 * @author Eric Negro
 */
void initialise_barbares(Map* map, int N, Game* game);

/** 
 * @brief Dirige un barbare vers une position donnée.
 * @param barbare L'unité barbare à diriger.
 * @param map La carte du jeu.
 * @param game La structure du jeu.
 * @author Eric Negro
 */
void dirige_barbare(Unit* barbare, Map* map, Game* game);

/**
 * @brief Trouve la cible pour un barbare donné.
 * @param game La structure du jeu.
 * @param barbare L'unité barbare.
 * @param map La carte du jeu.
 * @return Un pointeur vers la cible trouvée.
 * @author Eric Negro
 */
Point* Find_target_barbare(Game* game, Unit* barbare, Map* map);

/**
 * @brief Gère un combat entre deux unités.
 * @param x_attaquant La coordonnée x de la case où se trouve l'attaquant.
 * @param y_attaquant La coordonnée y de la case où se trouve l'attaquant.
 * @param x_defendant La coordonnée x de la case où se trouve le défendant.
 * @param y_defendant La coordonnée y de la case où se trouve le défendant.
 * @param map La carte du jeu.
 * @param game La structure du jeu.
 * @author Eric Negro
 */
void fightclub(int x_attaquant, int y_attaquant, int x_defendant, int y_defendant, Map* map, Game* game);

/**
 * @brief Gère les actions des barbares lors du tour des barbares.
 * @param map La carte du jeu.
 * @param game La structure du jeu.
 * @author Eric Negro
 */
void action_barbares(Map* map, Game* game);

/**
 * @brief Gère le tour des barbares, y compris la création de nouveaux camps et le déplacement des barbares existants.
 * @param map La carte du jeu.
 * @param N Le nombre maximum de camps barbares à maintenir sur la carte.
 * @param game La structure du jeu.
 * @author Eric Negro
 */
void tour_barbares(Map* map, int N, Game* game);

/** 
 * @brief Crée un barbare dans un camp donné.
 * @param camp Le camp où créer le barbare.
 * @param map La carte du jeu.
 * @param game La structure du jeu.
 * @author Eric Negro
 */
void create_barbare(Camp* camp, Map* map, Game* game);

/** 
 * @brief Compte le nombre de barbares en vie.
 * @param game La structure du jeu.
 * @return Le nombre de barbares en vie.
 * @author Louis Bernamont
 */
int nombre_barbares_en_vie(Game* game);
#endif
