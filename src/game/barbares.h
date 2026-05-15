#ifndef BARBARES_H
#define BARBARES_H
#include "deplacement.h"
#include "unit.h"
#include "cities.h"

typedef struct Camp{
    int x;
    int y;
} Camp;


int is_city_around(Map* map, int x, int y, int rayon);
int** get_all_free_case(Map* map);
void free_result_from_previous_function_lol(int** tabl);
int is_free(Map* map, int x, int y);
void create_camp(int x, int y, Map* map, Game* game);
void destroy_camp(int x, int y, Map* map, Game* game);
int* get_random_free_case(Map* map);
void create_random_camp(Map* map, Game* game);
void initialise_barbares(Map* map, int N, Game* game);
void dirige_barbare(int x_barbare, int y_barbare, Map* map, Game* game);
void fightclub(int x_attaquant, int y_attaquant, int x_defendant, int y_defendant, Map* map, Game* game);
void action_barbares(Map* map, Game* game);
void tour_barbares(Map* map, int N, Game* game);
void create_barbare(Camp* camp, Map* map, Game* game);


#endif
