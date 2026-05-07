#ifndef INPUT_H
#define INPUT_H
#include "../map.h"
#include "../game.h"

int handle_input(int ch, int *cursor_x, int *cursor_y, Map* map, Game* game); // Gère les entrées clavier pour déplacer le curseur et faire suivre la caméra. Retourne 1 si l'utilisateur souhaite quitter, sinon 0.

#endif