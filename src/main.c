#include <stdio.h>
#include <stdlib.h>
#include "game/game.h"
#include "game/map.h"
#include "game/deplacement.h"

int main(void) {

    Game* game = malloc(sizeof(Game));
    if (!game) return 1;

    game_init(game);

    printf("Vous etes au tour : %d\n", game->tour);
    game_next_turn(game);
    printf("Vous etes au tour : %d\n", game->tour);

    free(game);

    Map *test = malloc(sizeof(Map));
    if (!test) return 1;

    generate_map(test, 0);


    test->cases[0][1].TypeDeTerrain = Montagne;
    test->cases[0][5].TypeDeTerrain = Montagne;
    test->cases[1][5].TypeDeTerrain = Montagne;

    print_map(test);
    printf("\n\n");

    Noeux* goal = AStar(test, 1, 1, 0, 9);

    if (goal != NULL) {
        MarquerChemin(goal);
        PrintMapChemin(test);
    } else {
        printf("Aucun chemin trouvé\n");
    }

    free(test);

    return 0;
}
