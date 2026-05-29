#ifndef tech_
#define tech_
#include "../ressources/list.h"

struct Game;
/** @brief Structure représentant une technologie 
 * @param name : nom de la technologie
 * @param description : description de la technologie
 * @param cost : coût en science pour débloquer la technologie
 * @param status : 0 si la technologie est débloquée, 1 si elle est bloquée mais débloquable, 2 ou plus si elle est bloquée et que des technologies dont elle dépend ne sont pas encore débloquées
 * @param sons : liste des technologies qui dépendent de cette technologie
 * @param f : fonction à exécuter lorsque la technologie est débloquée, pour appliquer les effets désirés (peut changer dans la suite du projet)
 * @author Louis Bernamont
*/
struct _Tech{
    char *name; 
    char *description; 
    int cost; 
    int status; 
    List* sons;
    void (*f)(struct Game *); 
};
typedef struct _Tech Tech;
// Forward declaration to avoid circular include with game.h


/** @brief Structure représentant un nœud dans l'arbre des technologies
 * @param tech : pointeur vers la technologie associée
 * @param depth : profondeur du nœud dans l'arbre
 * @param posY : position verticale du nœud
 * @param visited : indicateur de visite du nœud
 * @param drawn : indicateur de dessin du nœud
 * @author Ilyes Yattou
 */
typedef struct _TechNode {
    Tech* tech;
    int depth; 
    int posY;
    int visited;
    int drawn;
} TechNode;

/** @brief Recherche un nœud dans l'arbre des technologies
 *  @param t La technologie à rechercher
 *  @return Un pointeur vers le nœud correspondant, ou NULL si non trouvé
 *  @author Ilyes Yattou
 */
TechNode* FindNode(Tech* t);


//On représente l'arbre des technologies par un graph orienté, lui même représenté par listes d'adjacence.

//Déclaration des fonctions

/** @brief Crée la racine de l'arbre des technologies
 *  @return Un pointeur vers la racine de l'arbre des technologies
 *  @author Louis Bernamont
 */
Tech* create_root(void);

/** @brief Crée une nouvelle technologie
 *  @param cost Le coût en science de la technologie
 *  @param name Le nom de la technologie
 *  @param des La description de la technologie
 *  @param f La fonction à exécuter lorsque la technologie est débloquée
 *  @return Un pointeur vers la technologie créée, ou NULL si une erreur d'allocation s'est produite
 *  @author Louis Bernamont
 */
Tech* create_tech(int cost, char* name, char* des, void (*f)(struct Game *));

/** @brief Initialise l'arbre complet des technologies
 *  @return La racine de l'arbre des technologies
 *  @author Louis Bernamont
 */
Tech* init_tech_tree(void);

/** @brief Ajoute une dépendance entre deux technologies
 *  @param father La technologie dont dépend la seconde technologie
 *  @param son La technologie qui dépend de la première technologie
 *  @author Louis Bernamont
 */
void add_dependency(Tech* father, Tech* son);

/** @brief Libère la mémoire allouée pour une technologie
 *  @param tech La technologie à libérer
 */
void free_list(List *list);

/** @brief Libère la mémoire allouée pour une technologie
 *  @param tech La technologie à libérer
 *  @author Louis Bernamont
 */
void free_tech(Tech* tech);

/** @brief Affiche les informations d'une technologie
 *  @param tech La technologie à afficher
 *  @author Louis Bernamont
 */
void unlock_tech(Tech* tech, struct Game* game);

/** @brief Affiche les informations d'une technologie
 *  @param tech La technologie à afficher
 *  @author Louis Bernamont
 */
void print_tech(Tech* tech);

/** @brief Connecte une technologie à la racine de l'arbre des technologies, ce qui la  rend débloquable d'office
 *  @param tech La technologie à connecter à la racine
 *  @param root La racine de l'arbre des technologies
 *  @author Louis Bernamont
 */
void connect_to_root(Tech* tech, Tech* root);

/** @brief Débloque la technologie actuellement sélectionnée par le joueur, si elle n'est pas déjà débloquée et que le joueur a assez de science pour la débloquer
 *  @author Louis Bernamont
 */
void unlock_current_tech(struct Game* game);

/** @brief Libère la mémoire allouée pour toutes les technologies de l'arbre des technologies, à partir de la racine
 *  @param root La racine de l'arbre des technologies
 *  @author Louis Bernamont
 */
void free_from_root(Tech* root);

/** @brief Vérifie si le joueur a gagné la partie, c'est à dire que toutes les technologies ont été débloquées
 *  @return 1 si le joueur a gagné la partie, 0 sinon
 *  @author Louis Bernamont
 */
int tech_victory(void);

//getters

/** @brief Vérifie si une technologie est débloquée
 *  @param tech La technologie à vérifier
 *  @return 1 si la technologie est débloquée, 0 sinon
 *  @author Louis Bernamont
 */
int is_unlocked(Tech* tech);

/** @brief Vérifie si une technologie est débloquable, c'est à dire que son status est égal à 1, ce qui signifie que toutes les technologies dont elle dépend sont débloquées
 *  @param tech La technologie à vérifier
 *  @return 1 si la technologie est débloquable, 0 sinon
 *  @author Louis Bernamont
 */
int is_unlockable(Tech* tech);

/**
 * @brief Sauvegarde la progression des technologies débloquées dans le jeu, en utilisant un entier où chaque bit représente l'état d'une technologie (1 pour débloquée, 0 pour bloquée)
 * @param game Le jeu dont on veut sauvegarder la progression des technologies
 * @return Un entier représentant la progression des technologies débloquées, où le i-ème bit correspond à l'état de la i-ème technologie dans le tableau nodes
 */
int save_tech_progress(void);

/** @brief Charge la progression des technologies débloquées depuis un entier où chaque bit représente l'état d'une technologie (1 pour débloquée, 0 pour bloquée)
 *  @param game Le jeu dans lequel on veut charger la progression des technologies
 *  @param progress L'entier représentant la progression des technologies débloquées
 *  @return 1 si le chargement est réussi, 0 sinon
 *  @author Louis Bernamont
 */
int load_tech_progress(struct Game* game, int progress);

/**
 * @brief Récupère l'index d'une technologie dans le tableau nodes, pour pouvoir sauvegarder et charger la progression des technologies de manière fiable
 * @param tech La technologie dont on veut récupérer l'index
 * @return L'index de la technologie dans le tableau nodes, ou -1 si la technologie n'est pas trouvée dans le tableau
 * @author Louis Bernamont
 */
int get_node_index(Tech* tech);

extern int to_unlock; //nombre de technologies restantes à débloquer pour atteindre la victoire. Si cette valeur atteint zéro, le joueur gagne la partie.


#define MAX_TECHS 1000
extern TechNode nodes[MAX_TECHS]; //tableau de tous les noeuds de l'arbre des technologies, pour pouvoir y accéder facilement lors du calcul de la profondeur et de la position en Y de chaque technologie.
extern int NodeCount; //nombre de noeuds dans l'arbre des technologie
extern int to_unlock; //nombre de technologies restantes à débloquer pour atteindre la victoire. Si cette valeur atteint zéro, le joueur gagne la partie.
extern Tech* current_tech; //technologie actuellement sélectionnée par le joueur.
extern Tech* ecriture; //technologie d'écriture, qui est utilisée dans plusieurs fonctions de cities.c, donc elle est déclarée en externe pour pouvoir y accéder depuis ce fichier.
extern Tech* maconnerie;
extern Tech* agriculture;
extern Tech* irrigation;
extern Tech* artisanat; 
extern Tech* commerce;
extern Tech* equitation;
extern Tech* chasse;
extern Tech* tech_menu_selected; //technologie actuellement sélectionnée dans le menu des technologies, qui peut être différente de current_tech si le joueur a sélectionné une technologie dans le menu mais ne l'a pas encore débloquée.

#endif
