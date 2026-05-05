#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list.h"

List* create_list(List* list, void* data, int data_size){
    List* sortie = malloc(sizeof(List));
    sortie->next = list;
    sortie->data = malloc(data_size);
    memcpy(sortie->data, data, data_size);
	return sortie;
}

void destroy_list(List* list){
    if(list == NULL) return;
    destroy_list(list->next);
    free(list->data);
    free(list);
}

void free_list(List* list){
    if(list == NULL) return;
    free_list(list->next);
    free(list);
}

int list_contains(List* list, void* data, int data_size){
    if(list == NULL) return 0;
    if(memcmp(list->data, data, data_size) == 0) return 1;
    return list_contains(list->next, data, data_size);
}

List* remove_from_list(List* list, void *data, int data_size){
    if(list == NULL) return NULL;
    if(memcmp(list->data, data, data_size) == 0){
        List* next = list->next;
        free(list->data);
        free(list);
        return remove_from_list(next, data, data_size);
    }
    list->next = remove_from_list(list->next, data, data_size);
    return list;
}

List* remove_from_list_by_index(List* list, int index){
    if (index < 0) return list;
    if(list == NULL) return NULL;
    if(index == 0){
        List* next = list->next;
        free(list->data);
        free(list);
        return remove_from_list_by_index(next, 0);
    }
    list->next = remove_from_list_by_index(list->next, index - 1);
    return list;
}

int list_size(List* list){
    if(list == NULL) return 0;
    return 1 + list_size(list->next);
}

void *get_from_list(List* list, int index){
    if(list == NULL) return NULL;
    if(index == 0) return list->data;
    return get_from_list(list->next, index - 1);
}

int get_list_size(List* list){
    if(list == NULL) return 0;
    return 1 + get_list_size(list->next);
}

List* list_copy(List* list){
    if(list == NULL) return NULL;
    List* copy = malloc(sizeof(List));
    copy->data = list->data; // Shallow copy of data pointer
    copy->next = list_copy(list->next); // Recursive copy of the rest of the list
    return copy;
}

List* list_copy_revove_index(List* list, int index){
    if(list == NULL) return NULL;
    if(index == 0){
        List* next = list->next;
        free(list->data);
        free(list);
        return list_copy_revove_index(next, 0);
    }
    List* copy = malloc(sizeof(List));
    copy->data = list->data; // Shallow copy of data pointer
    copy->next = list_copy_revove_index(list->next, index - 1); // Recursive copy of the rest of the list
    return copy;
}

List* list_copy_remove_data(List* list, void* data, int data_size){
    if(list == NULL) return NULL;
    if(memcmp(list->data, data, data_size) == 0){
        List* next = list->next;
        free(list->data);
        free(list);
        return list_copy_remove_data(next, data, data_size);
    }
    List* copy = malloc(sizeof(List));
    copy->data = list->data; // Shallow copy of data pointer
    copy->next = list_copy_remove_data(list->next, data, data_size); // Recursive copy of the rest of the list
    return copy;
}