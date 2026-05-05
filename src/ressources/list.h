#ifndef LIST_H
#define LIST_H

/** @brief Structure de liste chaînée générique
 *  @param data Pointeur vers les données stockées dans la liste
 *  @param next Pointeur vers l'élément suivant de la liste
 */
typedef struct _List{ 
    void *data; 
    struct _List *next;
} List;

/** @brief Crée une nouvelle liste chaînée
 *  @param list La liste existante
 *  @param data Les données à ajouter
 *  @param data_size La taille des données
 *  @return Un pointeur vers la nouvelle liste chaînée
 */
List* create_list(List* list, void* data, int data_size);

/** @brief Libère la mémoire allouée pour une liste chaînée
 *  @param list La liste à libérer
 */
void destroy_list(List* list);


/** @brief Vérifie si une liste contient une donnée
 *  @param list La liste à vérifier
 *  @param data Les données à chercher
 *  @param data_size La taille des données
 *  @return 1 si la liste contient la donnée, 0 sinon
 */

int list_contains(List* list, void* data, int data_size);

/** @brief Supprime la première occurrence d'une donnée dans une liste chaînée
 *  @param list La liste à modifier
 *  @param data Les données à supprimer
 *  @param data_size La taille des données
 *  @return Un pointeur vers la liste modifiée
 */
List* remove_from_list(List* list, void *data, int data_size);

/** @brief Récupère une donnée à partir d'un index
 *  @param list La liste à parcourir
 *  @param index L'index de la donnée à récupérer
 *  @return Un pointeur vers les données récupérées, ou NULL si l'index est invalide
 */
void *get_from_list(List* list, int index);

/** @brief Récupère la taille d'une liste chaînée
 *  @param list La liste à mesurer
 *  @return La taille de la liste
 */
int get_list_size(List* list);

/** @brief Supprime une donnée à partir d'un index
 *  @param list La liste à modifier
 *  @param index L'index de la donnée à supprimer
 *  @return Un pointeur vers la liste modifiée
 */
List* remove_from_list_by_index(List* list, int index);

/** @brief Récupère la taille d'une liste chaînée
 *  @param list La liste à mesurer
 *  @return La taille de la liste
 */
int list_size(List* list);

/** @brief Crée une copie d'une liste chaînée
 *  @param list La liste à copier
 *  @return Un pointeur vers la nouvelle liste chaînée, ou NULL si une erreur d'allocation s'est produite
 */
List* list_copy(List* list);

/** @brief Libère la mémoire allouée pour une liste chaînée, sans libérer les données pointées par les éléments de la liste
 *  @param list La liste à libérer
 */
void free_list(List* list);

List* list_copy_remove_data(List* list, void* data, int data_size);


#endif // LIST_H