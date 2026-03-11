#include "game.h"

void game_init(Game* game) {
    game->tour = 1;
    game->status = 0; // en cours
}

void game_next_turn(Game* game) {
    if (game->status == 0) {
        game->tour++;
    // c'est ici qu'on changera le status si victoire ou defaite
    }
}

void game_end(Game* game) {
    game->status = 2; // defaite
}