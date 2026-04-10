#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "technologies.h"

int to_unlock = 0; //initialisation du nombre de technologies restantes à débloquer pour atteindre la victoire. Cette valeur est incrémentée à chaque fois qu'une technologie est créée, et décrémentée à chaque fois qu'une technologie est débloquée. Si cette valeur atteint zéro, le joueur gagne la partie.
int sci = 0;
Tech* current_tech = NULL;

static char* duplicate_string(const char* source){
    if(source == NULL){
        return NULL;
    }
    size_t len = strlen(source) + 1;
    char* copy = malloc(len * sizeof(char));
    if(copy == NULL){
        return NULL;
    }
    memcpy(copy, source, len);
    return copy;
}

int is_unlockable(Tech* tech){
    return(tech->status==1);
}

Tech* create_root(void){ //sortie: racine de l'arbre des technologies
    Tech* tech = malloc(sizeof(Tech));
    tech->cost = 0;
    tech->status = 0; //la racine est débloquée d'office
    tech->name = duplicate_string("root");
    tech->description = duplicate_string("Root technology, you should not see this.");
    tech->f = NULL;
    tech->sons = NULL;
    return tech;
}


Tech* create_tech(int cost, char* name, char* des, void (*f)(void)){ //sortie: pointeur vers la technologie créée
    Tech* tech = malloc(sizeof(Tech));
    if(tech == NULL){
        return NULL;
    }
    tech->name = duplicate_string(name);
    tech->description = duplicate_string(des);
    if(tech->name == NULL || tech->description == NULL){
        free(tech->name);
        free(tech->description);
        free(tech);
        return NULL;
    }
    tech->cost = cost;
    tech->f = f;
    tech->status = 1; //les technologies sont toutes bloquées au début
    tech->sons = NULL;
    to_unlock++;
    return tech;
}

void print_tech(Tech* tech){ //affiche les informations d'une technologie, ainsi que les noms de ses fils
    printf("Tech: %s\nDescription: %s\nCost: %d\nStatus: %d\n", tech->name, tech->description, tech->cost, tech->status);
    printf("Sons:\n");
    for(List* l = tech->sons; l != NULL; l = l->next){
        printf("- %s\n", l->tech->name);
    }
}

void connect_to_root(Tech* tech, Tech* root){
    add_dependency(root, tech);
    tech->status = 1; //les technologies connectées à la racine sont débloquées d'office
}

void add_dependency(Tech* father, Tech* son){ //ajoute une dépendance entre deux technologies, c'est à dire que la technologie 'son' ne peut être débloquée que si la technologie 'father' est débloquée
    father->sons = create_list(father->sons,son);
    son->status++;
}

void unlock_tech(Tech* tech){ //débloque une technologie, c'est à dire que son status passe de 1 à 0, et que les technologies qui en dépendent voient leur status décrémenté de 1 (ainsi, une technologie ne peut être débloquée que si toutes les technologies dont elle dépend sont débloquées)
    if(current_tech != NULL && current_tech != tech && tech->status == 1){
        sci = sci / 2; //si une technologie est déjà sélectionnée, on perd la moitié de la science accumulée
        current_tech = tech;
    }
    if(tech->cost <= sci && tech->status == 1){
        sci = 0;
        tech->status = 0;
        tech->f();
        for(List* l = tech->sons; l != NULL; l = l->next){
            l->tech->status--;
        }
        current_tech = NULL;
        to_unlock--;
    }
    else if(tech->status == 1){
        current_tech = tech;
    }
}

int is_unlocked(Tech* tech){ //sortie: 0 si la technologie est débloquée, 1 sinon
    return tech->status == 0;
}

void free_list(List *list){ //libère la mémoire allouée pour une liste chainée de technologies
    if(NULL==list){
        return;
    }
    List *res = list->next;
    free_list(res);
    free(list);
}

void free_tech(Tech* tech){ //libère la mémoire allouée pour une technologie
    if(tech == NULL){
        return;
    }
    free_list(tech->sons);
    free(tech->name);
    free(tech->description);
    free(tech);
}

List* create_list(List* list, Tech* tech){ //sortie: nouvelle liste chainée contenant la technologie tech, suivie de la liste list
    List* sortie = malloc(sizeof(List));
    sortie->next = list;
    sortie->tech = tech;
    return sortie;
}

List* delete_elt_list(Tech* elt, List* list){ //sortie: nouvelle liste chainée obtenue en supprimant la technologie elt de la liste list (si elle y est présente, sinon la liste est retournée inchangée)
    List* head = list;

    while(head != NULL && head->tech == elt){
        List* next = head->next;
        free(head);
        head = next;
    }

    for(List* current = head; current != NULL && current->next != NULL; ){
        if(current->next->tech == elt){
            List* to_delete = current->next;
            current->next = to_delete->next;
            free(to_delete);
        } else {
            current = current->next;
        }
    }

    return head;
}

void print_list(List* list){ //affiche les noms des technologies contenues dans la liste
    for(List* l = list; l != NULL; l = l->next){
        printf("%s\n", l->tech->name);
    }
}
void unlock_current_tech(void){ //débloque la technologie actuellement sélectionnée par le joueur, si elle n'est pas déjà débloquée et que le joueur a assez de science pour la débloquer
    if(current_tech != NULL){
        unlock_tech(current_tech);
    }
}

void free_from_root(Tech* root){//libère la mémoire allouée pour toutes les technologies de l'arbre des technologies, à partir de la racine
    List* visited = NULL;
    List* to_visit = create_list(NULL,root);
    while (to_visit != NULL){
        Tech* current = to_visit->tech;
        to_visit = delete_elt_list(current, to_visit);
        if(delete_elt_list(current, visited) != visited){ //si la technologie courante a déjà été visitée, on ne la visite pas à nouveau
            continue;
        }
        visited = create_list(visited, current);
        for(List* l = current->sons; l != NULL; l = l->next){
            to_visit = create_list(to_visit, l->tech);
        }
    }
    for(List* l = visited; l != NULL; l = l->next){
        free_tech(l->tech);
    }
    free_list(visited);
    free_list(to_visit);

}

int tech_victory(void){ //sortie: 1 si le joueur a gagné la partie, c'est à dire que toutes les technologies ont été débloquées, 0 sinon
    return to_unlock == 0;
}
