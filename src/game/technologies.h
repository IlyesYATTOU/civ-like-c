#ifndef tech_
#define tech_
#include "../ressources/list.h"
//Définition des structures
struct _Tech;
struct _List;

struct _Tech{
    char *name; //pointeur vers la case mémoire contenant le nom de la technologie
    char *description; //pointeur vers la case mémoire contenant la description de la technologie
    int cost; //coût en 'science'
    int status; 
    List* sons;
    void (*f)(void); //fonction qui s'executera quand la recherche de la technologie sera complété, pour appliquer les effets désirés (peut changer dans la suite du projet). 
};
typedef struct _Tech Tech;

//On représente l'arbre des technologies par un graph orienté, lui même représenté par listes d'adjacence.

//Déclaration des fonctions
Tech* create_root(void);
Tech* create_tech(int cost, char* name, char* des, void (*f)(void));

void add_dependency(Tech* father, Tech* son);
void free_list(List *list);
void free_tech(Tech* tech);
void unlock_tech(Tech* tech);
void print_tech(Tech* tech);
void connect_to_root(Tech* tech, Tech* root);
void unlock_current_tech(void);
void free_from_root(Tech* root);
int tech_victory(void);

//getters

int is_unlocked(Tech* tech);
int is_unlockable(Tech* tech);

extern int sci; //Définition de la valeure de science.
extern int to_unlock; //nombre de technologies restantes à débloquer pour atteindre la victoire. Si cette valeur atteint zéro, le joueur gagne la partie.
extern Tech* current_tech; //technologie actuellement sélectionnée par le joueur.
#endif
