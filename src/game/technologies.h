#ifndef tech_
#define tech_
//Définition des structures
struct _Tech;
struct _List;
typedef struct _List List;
struct _Tech{
    char *name; //pointeur vers la case mémoire contenant le nom de la technologie
    char *description; //pointeur vers la case mémoire contenant la description de la technologie
    int cost; //coût en 'science'
    int status; 
    List* sons;
    void (*f)(void); //fonction qui s'executera quand la recherche de la technologie sera complété, pour appliquer les effets désirés (peut changer dans la suite du projet). 
};
<<<<<<< HEAD
typedef struct _Tech Tech;

=======

typedef struct _Tech Tech;

typedef struct _TechNode {
    Tech* tech;
    int depth; 
    int posY;
    int visited;
    int drawn;
} TechNode;



>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
//On représente l'arbre des technologies par un graph orienté, lui même représenté par listes d'adjacence.
struct _List{ //structure de liste chainée
    Tech* tech; //tête de liste
    struct _List *next; //Queue de liste
};

//Déclaration des fonctions
Tech* create_root(void);
Tech* create_tech(int cost, char* name, char* des, void (*f)(void));
List* create_list(List* list, Tech* tech);
List* delete_elt_list(Tech* elt, List* List);

void add_dependency(Tech* father, Tech* son);
void free_list(List *list);
void free_tech(Tech* tech);
void unlock_tech(Tech* tech);
int is_unlocked(Tech* tech);
int is_unlockable(Tech* tech);
void print_tech(Tech* tech);
void connect_to_root(Tech* tech, Tech* root);
void unlock_current_tech(void);
void free_from_root(Tech* root);
int tech_victory(void);
<<<<<<< HEAD

=======
Tech* init_tech_tree(void);
void ComputeYPos(Tech* tech, int* currentY);
void ComputeDepth(Tech* tech, int depth);
TechNode* FindNode(Tech* t);


#define MAX_TECHS 1000
extern TechNode nodes[MAX_TECHS]; //tableau de tous les noeuds de l'arbre des technologies, pour pouvoir y accéder facilement lors du calcul de la profondeur et de la position en Y de chaque technologie.
extern int NodeCount; //nombre de noeuds dans l'arbre des technologie
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
extern int sci; //Définition de la valeure de science.
extern int to_unlock; //nombre de technologies restantes à débloquer pour atteindre la victoire. Si cette valeur atteint zéro, le joueur gagne la partie.
extern Tech* current_tech; //technologie actuellement sélectionnée par le joueur.
#endif
