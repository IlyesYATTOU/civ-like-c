#include <stdio.h>
#include <stdlib.h>
#include "game/game.h"
#include "game/map.h"
#include "game/deplacement.h"

int main(void) {
    Game* game = malloc(sizeof(Game));
    game_init(game);

    printf("Vous etes au tour : %d\n", game->tour);
    game_next_turn(game);
    printf("Vous etes au tour : %d\n", game->tour);

    free(game);
    Map *test = malloc(sizeof(Map));
    generate_map(test);
    print_map(test);
    Noeux* chemin = AStar(test, 0, 0, 9, 9); // Exemple de recherche de chemin
    AfficherChemin(chemin);
    MarquerChemin(chemin);
    PrintMapChemin(test);   
    return 0;

}
