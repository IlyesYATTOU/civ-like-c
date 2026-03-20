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
    test->TypeDeTerrain[0][1] = Montagne;
    test->TypeDeTerrain[0][5] = Montagne;
    test->TypeDeTerrain[1][5] = Montagne;
    print_map(test);
    Noeux* goal = AStar(test, 1,1, 0,9);

    AfficherChemin(goal);

    MarquerChemin(goal);

    PrintMapChemin(test);
    return 0;

}
