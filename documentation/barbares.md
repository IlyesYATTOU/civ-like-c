int is_city_around(Map* map, int x, int y, int rayon);

Détermine si il y a une ville dans le rayon indiqué de la case. 1 si oui

int** get_all_free_case(Map* map);

Récupère toutes les cases libres de la carte

void free_result_from_previous_function_lol(int** tabl);

libère le résultat de la fonction précédente

int is_free(Map* map, int x, int y);

Détermine si la case est libre pour la création d'un camp barbare

int* get_random_free_case(Map* map);

Récupère une case libre aléatoire

void create_random_camp(Map* map, Game* game);

Crée un camp de barbare sur une case libre aléatoire

void initialise_barbares(Map* map, int N, Game* game);

Initialise les barbares au début de la partie

void dirige_barbare(Unit* barbare, Map* map, Game* game);

Déplace un barbare pendant son tour

void action_barbares(Map* map, Game* game);

Gère le déplacement de tous les barbares

void tour_barbares(Map* map, int N, Game* game);

Gère le tour des barbares (la fonction qu'on lance à chaque tour)

void create_barbare(Camp* camp, Map* map, Game* game);

Crée une unité barbare


deplacement.h:


void MoveUnitToCase(Map* map, Unit* unit, int x, int y);

Déplace une unité vers la case indiquée, sans tenir compte des PM ou de la possibilité du déplacement

void MoveUnitToDestination(Game* game, Map* map, Unit* unit, int x_destination, int y_destination);

Fait le déplacement le plus grand possible pour s'approcher de la destination, en tenant compte des PM. Initie un combat si une unité ennemie est rencontrée.
