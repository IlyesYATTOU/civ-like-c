#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "../src/game/barbares.h"
#define Test(x) fprintf(stderr,"\x1b[36m" x "\033[0m")
#define TestOK(x) fprintf(stderr, "\033[32m" x "\033[0m")


void print_liste_case(int** list)
{
    for (int i = 1; i<list[0][0]; i++)
    {
        printf("x: %d | y: %d\n", list[i][0], list[i][1]);
    }
}


void test(Map* map, Game* game){
    Test("Cherche cases libre\n");
    int** test = get_all_free_case(map);
    TestOK("Yeepi!\n");
    free_result_from_previous_function_lol(test);

    Test("Récupère une case aléatoire\n");

    int* random_case = get_random_free_case(map);
    printf("x: %d | y: %d\n", random_case[0], random_case[1]);
    TestOK("Yeepi!\n");
    free(random_case);
    (void)game;
}

int main(){
    Game* game = malloc(sizeof(Game));

    game_init(game);
    Map* map = malloc(sizeof(Map));
    generate_map(map, 1);
    test(map, game);
    
    destroy_map(map);
    free(game);


    return 0;
}
