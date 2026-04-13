#ifndef CITIES_H
#define CITIES_H
#include "game.h"
#include "map.h"

/** @brief Crée une nouvelle ville sur la carte
 *  @param game Le jeu
 *  @param map La carte
 *  @param x La position x de la ville
 *  @param y La position y de la ville
 *  @return 1 si la ville a été créée avec succès, 0 sinon
 */
int city_create(Game* game, Map* map, int x, int y);


/** @brief Vérifie si une ville est plus âgée qu'une autre
 *  @param city1 La première ville
 *  @param city2 La deuxième ville
 *  @param game Le jeu
 *  @return 1 si city1 est plus âgée que city2, 0 sinon ou si l'une des deux villes est NULL
 */
int city_is_older(Ville* city1, Ville* city2, Game* game);

/** @brief Récupère une ville par sa position
 *  @param map La carte
 *  @param x L'abscisse x de la ville
 *  @param y L'ordonnée y de la ville
 *  @return Un pointeur vers la ville trouvée, ou NULL si aucune ville n'est présente à cette position
 */
Ville* city_get_by_position(Map* map, int x, int y);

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
int city_exists(Map* map, int x, int y);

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
void city_add_tile(Ville* city, int x, int y, Map* map, Game* game);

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
void city_remove_tile(Ville* city, int x, int y, Map* map);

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
 
#endif // CITIES_H
