#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "../src/game/game.h"
#include "../src/game/map.h"
#define Test(x) fprintf(stderr,"\x1b[36m" x "\033[0m")
#define TestOK(x) fprintf(stderr, "\033[32m" x "\033[0m")


void print_liste_case(int** list)
{
    for (int i = 1; i<list[0]; i++)
    {
        printf("x: %d | y: %d\n", list[i][0], list[i][1]);
    }
}


void test(Map* map, Game* game){
    Test("Cherche cases libre");
    int** test = get_all_free_case(map);
    print_liste_case(test);
    TestOK("Yeepi!")
}

int main(){
    Game* game = malloc(sizeof(Game));

    game_init(game);
    Map* map = malloc(sizeof(Map));
    generate_map(map, 1);
    test(map, game);
    

    return 0;
}
