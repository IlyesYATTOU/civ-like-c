#ifndef CITIES_H
#define CITIES_H
#include "map.h"

/** @brief Crée une nouvelle ville sur la carte
 *  @param game Le jeu
 *  @param map La carte
 *  @param x L'abscisse x du centre de la ville
 *  @param y L'ordonnée y du centre de la ville
 *  @return 1 si la ville a été créée avec succès, 0 sinon
 */
int city_create(Game* game, Map* map, int y, int x);


/** @brief Vérifie si une ville est plus âgée qu'une autre
 *  @param city1 La première ville
 *  @param city2 La deuxième ville
 *  @param game Le jeu
 *  @return 1 si city1 est plus âgée que city2, 0 sinon ou si l'une des deux villes est NULL
 */
int city_is_older(Ville* city1, Ville* city2, Game* game);

/** @brief Récupère une ville par sa position
 *  @param map La carte
 *  @param x L'abscisse x du centre de la tuile
 *  @param y L'ordonnée y du centre de la tuile
 *  @return Un pointeur vers la ville trouvée, ou NULL si aucune ville n'est présente à cette position
 */
Ville* city_get_by_position(Map* map, int y, int x);

/** @brief Détruit une ville
 *  @param game Le jeu
 *  @param map La carte
 *  @param city La ville à détruire
 */
void city_destroy(Game* game, Map* map, Ville* city);

/** @brief Compte le nombre de villes dans le jeu
 *  @param game Le jeu
 *  @return Le nombre de villes
 */
int number_of_cities(Game* game);

/** @brief Vérifie si une ville existe à une position donnée
 *  @param map La carte
 *  @param x L'abscisse x à vérifier
 *  @param y L'ordonnée y à vérifier
 *  @return 1 si une ville existe à cette position, 0 sinon
 */
int city_exists(Map* map, int y, int x);

/** @brief Vérifie si une ville est détruite
 *  @param city La ville à vérifier
 *  @return 1 si la ville est détruite, 0 sinon
 */
int city_is_destroyed(Ville* city);

/** @brief Attaque une ville
 *  @param game Le jeu
 *  @param map La carte
 *  @param city La ville à attaquer
 *  @param damage Les dégâts à infliger à la ville
 */
void city_attack(Game* game, Map* map, Ville* city, int damage);

/** @brief Ajoute une case à une ville
 *  @param city La ville à laquelle ajouter la case
 *  @param x L'abscisse x de la case à ajouter
 *  @param y L'ordonnée y de la case à ajouter
 *  @param map La carte
 *  @param game Le jeu
 */
void city_add_tile(Ville* city, int y, int x, Map* map, Game* game);

/** @brief Ajoute plusieurs cases à une ville
 *  @param city La ville à laquelle ajouter les cases
 *  @param map La carte
 *  @param nb Le nombre de cases à ajouter
 *  @param voisins Un tableau contenant les positions des cases à ajouter
 *  @param game Le jeu
 */
void city_add_multiple_tiles(Ville* city, Map* map, int nb, int **voisins, Game* game);

/** @brief Retire une case d'une ville
 *  @param city La ville de laquelle retirer la case
 *  @param x L'abscisse  x de la case à retirer
 *  @param y L'ordonnée y de la case à retirer
 *  @param map La carte
 *  @param game Le jeu
 */
void city_remove_tile(Ville* city, int y, int x, Map* map);

/** @brief Retire plusieurs cases d'une ville
 *  @param city La ville de laquelle retirer les cases
 *  @param map La carte
 *  @param nb Le nombre de cases à retirer
 *  @param voisins Un tableau contenant les positions des cases à retirer
 *  @param game Le jeu
 */
void city_remove_multiple_tiles(Ville* city, Map* map, int nb, int **voisins);

/** @brief Met à jour la taille d'une ville en fonction de sa population
 *  @param city La ville à mettre à jour
 *  @param map La carte
 *  @param game Le jeu
 */
void city_update_size(Ville* city, Map* map, Game* game);

/** @brief Met à jour la population d'une ville en fonction de sa nourriture
 *  @param game Le jeu
 *  @param map La carte
 *  @param city La ville à mettre à jour
 */
void city_update_population(Game* game, Map* map, Ville* city);

/** @brief Met à jour la science d'une ville en fonction de sa population
 *  @param game Le jeu
 *  @param map La carte
*/
void city_update_all_sizes(Game* game, Map* map);

/** @brief Met à jour la population de toutes les villes
 *  @param game Le jeu
 *  @param map La carte
 */
void city_update_all_populations(Game* game, Map* map);

/** @brief Ajoute un projet à une ville
 *  @param city La ville à laquelle ajouter le projet
 *  @param type Le type de projet à ajouter
 */
void city_add_project(Ville* city, Projet_type type);

/** @brief Termine un projet d'une ville
 *  @param game Le jeu
 *  @param map La carte
 *  @param city La ville dont le projet doit être terminé
 */
void city_complete_project(Game* game, Map* map, Ville* city);

/** @brief Met à jour la défense d'une ville en fonction de sa population et de ses bâtiments
 *  @param city La ville à mettre à jour
 */
void city_update_defense(Ville* city);

/** @brief Met à jour la défense de toutes les villes
 *  @param game Le jeu
 */
void city_update_all_defenses(Game* game);

/** @brief Met à jour la santé d'une ville en fonction de sa défense et de son statut d'attaque
 *  @param city La ville à mettre à jour
 */
void city_update_health(Ville* city);

/** @brief Met à jour la santé de toutes les villes
 *  @param game Le jeu
 */
void city_update_all_healths(Game* game);

/** @brief Calcule le coût d'entretien de toutes les villes
 *  @param game Le jeu
 *  @return Le coût d'entretien total des villes
 */
int entretien_cities(Game* game);

/** @brief Met à jour l'or du jeu et sacrifie une unitée ou lance une grève si le joueur n'a plus d'or
 *  @param game Le jeu
 *  @param map La carte
 */
void update_gold(Game* game, Map* map);

/** @brief Divise la production de toutes les villes par deux lors d'une grève
 *  @param game Le jeu
 */
void half_production(Game* game);

/** @brief getter pour verifier qu'aucune des villes n'a de production, utilisé pour vérifier les conditions de grève
 *  @param game Le jeu
 *  @return 1 si aucune ville n'a de production, 0 sinon
 */
int cities_no_production(Game* game);

/** @brief Met à jour la production d'une ville si elle a un projet en cours
 *  @param game Le jeu
 *  @param map La carte
 *  @param city La ville à mettre à jour
 */
void city_update_production(Game* game, Map* map, Ville* city);

/** @brief Met à jour la production de toutes les villes
 *  @param game Le jeu
 *  @param map La carte
 */
void city_update_all_productions(Game* game, Map* map);

/** @brief Étend une ville de manière récursive jusqu'à une distance donnée
 *  @param city La ville à étendre
 *  @param map La carte
 *  @param game Le jeu
 *  @param y L'ordonnée y du centre de la ville
 *  @param x L'abscisse x du centre de la ville
 *  @param distance La distance maximale d'expansion
 */
void city_expand_recursive(Ville* city, Map* map, Game* game, int y, int x, int distance);

/** @brief Réduit une ville à une taille spécifique
 *  @param city La ville à réduire
 *  @param map La carte
 *  @param nouvelle_taille La nouvelle taille de la ville
 */
void city_shrink_to_size(Ville* city, Map* map, int nouvelle_taille);

/** @brief Calcule la population totale de toutes les villes, utile pour calculer le score
 *  @param game Le jeu
 *  @return La population totale de toutes les villes
 */
int city_total_population(Game* game);

/** @brief Convertit un pointeur vers une structure de bâtiments en un entier
 *  @param batiments La structure de bâtiments à convertir
 *  @return L'entier représentant les bâtiments
 */
int batiment_to_int(Batiments* batiments);

/** @brief Convertit un entier en une structure de bâtiments et force la construction des bâtiments correspondants dans une ville
 *  @param value L'entier à convertir
 *  @param game Le jeu
 *  @param city La ville dans laquelle construire les bâtiments
 *  @return 1 si la conversion et la construction ont réussi, 0 sinon
 */
int int_to_batiment(int value, Game* game, Ville* city);

/** @brief Force la construction d'un projet dans une ville
 *  @param city La ville dans laquelle construire le projet
 *  @param type Le type de projet à construire
 *  @param game Le jeu
 *  @return 1 si le projet a été construit avec succès, 0 sinon
 */
int force_build(Ville* city, Projet_type type, Game* game);

/** @brief Vérifie si le joueur a remporté la victoire territoriale en ayant au moins 10 villes pendant 5 tours consécutifs
 *  @param game Le jeu
 *  @return 1 si le joueur a remporté la victoire, 0 sinon
 */
int city_victory(Game* game);

/** @brief Convertit un pointeur vers un projet en un entier
 *  @param projet Le projet à convertir
 *  @return L'entier représentant le projet
 */
int city_projet_to_int(Projet* projet);

/** @brief Convertit un entier en un type de projet
 *  @param value L'entier à convertir
 *  @return Le type de projet correspondant
 */
Projet_type int_to_projet(int value);

extern int turn_with_ten_cities;
extern int tour_sans_prod;
extern bool strike;
extern bool sacrificed;
#endif // CITIES_H
