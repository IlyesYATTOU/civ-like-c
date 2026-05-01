#ifndef INPUT_H
#define INPUT_H
<<<<<<< HEAD

int handle_input(int ch, int *cursor_x, int *cursor_y); // Gère les entrées clavier pour déplacer le curseur et faire suivre la caméra. Retourne 1 si l'utilisateur souhaite quitter, sinon 0.
=======
#include "../map.h"

int handle_input(int ch, int *cursor_x, int *cursor_y, Map* map); // Gère les entrées clavier pour déplacer le curseur et faire suivre la caméra. Retourne 1 si l'utilisateur souhaite quitter, sinon 0.
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081

#endif