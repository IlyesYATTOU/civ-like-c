#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "map.h"

/** @brief Sauvegarde le jeu dans un fichier .csv
 * @param game Le jeu à sauvegarder
 * @param map La carte du jeu à sauvegarder
 * @param filename Le nom du fichier dans lequel sauvegarder
 * @return 1 si la sauvegarde a réussi, 0 sinon
 */
int save_game(Game* game, Map* map, const char* filename);

/** @brief Charge l'état du jeu à partir d'un fichier
 * @param game Le jeu à charger
 * @param map La carte du jeu à charger
 * @param filename Le nom du fichier à partir duquel charger
 * @return 1 si le chargement a réussi, 0 sinon
 */
int load_game(Game* game, Map* map, const char* filename);