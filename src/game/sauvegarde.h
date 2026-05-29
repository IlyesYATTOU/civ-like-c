#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "map.h"

/** @brief Sauvegarde le jeu dans un fichier .csv
 * @param game Le jeu à sauvegarder
 * @param map La carte associée au jeu à sauvegarder
 * @param filename Le nom du fichier dans lequel sauvegarder
 * @return 1 si la sauvegarde a réussi, 0 sinon
 */
int save_game(Game* game, Map* map, const char* filename);

/** @brief Charge l'état du jeu à partir d'un fichier
 * @param game Le jeu à charger
 * @param map La carte sur laquelle charger le jeu
 * @param filename Le nom du fichier à partir duquel charger
 * @return 1 si le chargement a réussi, 0 sinon
 */
int load_game(Game* game, Map* map, const char* filename);

/** @brief Recrée une unité à partir de ses caractéristiques
 * @param game Le jeu dans lequel recréer l'unité
 * @param map La carte sur laquelle recréer l'unité
 * @param type Le type de l'unité à recréer
 * @param x La coordonnée x de l'unité à recréer
 * @param y La coordonnée y de l'unité à recréer
 * @param hp Les points de vie de l'unité à recréer
 * @param attack La valeur d'attaque de l'unité à recréer
 * @param defense La valeur de défense de l'unité à recréer
 * @param ally Indique si l'unité est alliée (1) ou ennemie (0)
 * @param pm Les points de mouvement de l'unité à recréer
 * @param id L'identifiant unique de l'unité à recréer
 * @return 1 si la recréation a réussi, 0 sinon
 */
int recreate_unit(Game* game, Map* map, int type, int x, int y, int hp, int attack, int defense, int ally, int pm, int id);

/** @brief Recrée une ville à partir de ses caractéristiques
 * @param game Le jeu dans lequel recréer la ville
 * @param map La carte sur laquelle recréer la ville
 * @param x La coordonnée x de la ville à recréer
 * @param y La coordonnée y de la ville à recréer
 * @param population La population de la ville à recréer
 * @param production La production de la ville à recréer
 * @param hp Les points de vie de la ville à recréer
 * @param id L'identifiant unique de la ville à recréer
 * @param food_total La quantité totale de nourriture produite par la ville à recréer
 * @param batiments Un entier représentant les bâtiments présents dans la ville à recréer (utilisé pour reconstruire la structure des bâtiments)
 * @param projet Un entier représentant le projet en cours de la ville à recréer
 * @return 1 si la recréation a réussi, 0 sinon
 */
int recreate_city(Game* game, Map* map, int x, int y, int population, int production, int hp, int id, int food_total, int batiments, int projet);