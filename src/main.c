#include <stdio.h>
#include <stdlib.h>
#include "game/game.h"
#include "game/map.h"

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
    return 0;

}
