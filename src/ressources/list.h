#ifndef LIST_H
#define LIST_H

typedef struct _List{ //structure de liste chainée
    void *data; //tête de liste
    struct _List *next; //Queue de liste
} List;

List* create_list(List* list, void* data, int data_size); //sortie: nouvelle liste chainée contenant la donnée data, suivie de la liste list
void destroy_list(List* list);
int list_contains(List* list, void* data, int data_size); //retourne 1 si la liste contient la donnée data, 0 sinon
List* remove_from_list(List* list, void *data, int data_size); //supprime la première occurrence de data dans la liste
void *get_from_list(List* list, int index);
int get_list_size(List* list);

#endif // LIST_H