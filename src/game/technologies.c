#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "technologies.h"
#include "../ressources/list.h"
#include "game.h"

int to_unlock = 0; //initialisation du nombre de technologies restantes à débloquer pour atteindre la victoire. Cette valeur est incrémentée à chaque fois qu'une technologie est créée, et décrémentée à chaque fois qu'une technologie est débloquée. Si cette valeur atteint zéro, le joueur gagne la partie.
#define sci = game->science_totale; //macro pour accéder à la science totale du jeu, utilisée dans les fonctions d'unlock de technologies pour vérifier si le joueur a assez de science pour débloquer une technologie et pour appliquer la pénalité de perdre la moitié de la science accumulée lorsqu'on sélectionne une technologie à débloquer alors qu'une autre est déjà sélectionnée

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

Tech* create_root(void){ 
    Tech* tech = malloc(sizeof(Tech));
    tech->cost = 0;
    tech->status = 0; //la racine est débloquée d'office
    tech->name = duplicate_string("root");
    tech->description = duplicate_string("Root technology, you should not see this.");
    tech->f = NULL;
    tech->sons = NULL;
    return tech;
}


Tech* create_tech(int cost, char* name, char* des, void (*f)(void)){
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

void print_tech(Tech* tech){
    printf("Tech: %s\nDescription: %s\nCost: %d\nStatus: %d\n", tech->name, tech->description, tech->cost, tech->status);
    printf("Sons:\n");
    for(List* l = tech->sons; l != NULL; l = l->next){
        Tech* son = *(Tech**)l->data;
        printf("- %s\n", son->name);
    }
}

void connect_to_root(Tech* tech, Tech* root){
    add_dependency(root, tech);
    tech->status = 1; //les technologies connectées à la racine sont débloquées d'office
}

void add_dependency(Tech* father, Tech* son){ 
    father->sons = create_list(father->sons, &son, sizeof(Tech*));
    son->status++;
}

void unlock_tech(Tech* tech, Game* game){ 
    if(game->current_tech != NULL && game->current_tech != tech && tech->status == 1){
        game->science_totale = game->science_totale / 2; //si une technologie est déjà sélectionnée, on perd la moitié de la science accumulée
        game->current_tech = tech;
    }
    if(tech->cost <= game->science_totale && tech->status == 1){
        game->science_totale = 0;
        tech->status = 0;
        if (tech->f != NULL) {
            tech->f();
        }
        for(List* l = tech->sons; l != NULL; l = l->next){
            Tech* son = *(Tech**)l->data;
            son->status--;
        }
        game->current_tech = NULL;
        to_unlock--;
    }
    else if(tech->status == 1){
        game->current_tech = tech;
    }
}

int is_unlocked(Tech* tech){ 
    return tech->status == 0;
}

void free_list(List *list){ 
    if(NULL==list){
        return;
    }
    List *res = list->next;
    free_list(res);
    free(list->data);
    free(list);
}

void free_tech(Tech* tech){
    if(tech == NULL){
        return;
    }
    free_list(tech->sons);
    free(tech->name);
    free(tech->description);
    free(tech);
}


void unlock_current_tech(Game* game){
    if(game->current_tech != NULL){
        unlock_tech(game->current_tech, game);
    }
}

void free_from_root(Tech* root){
    List* visited = NULL;
    List* to_visit = create_list(NULL, &root, sizeof(Tech*));
    while (to_visit != NULL){
        Tech* current = *(Tech**)to_visit->data;
        to_visit = remove_from_list(to_visit, &current, sizeof(Tech*));
        if(list_contains(visited, &current, sizeof(Tech*))){ //si la technologie courante a déjà été visitée, on ne la visite pas à nouveau
            continue;
        }
        visited = create_list(visited, &current, sizeof(Tech*));
        for(List* l = current->sons; l != NULL; l = l->next){
            Tech* son = *(Tech**)l->data;
            to_visit = create_list(to_visit, &son, sizeof(Tech*));
        }
    }
    for(List* l = visited; l != NULL; l = l->next){
        free_tech(*(Tech**)l->data);
    }
    free_list(visited);
    free_list(to_visit);

}

int tech_victory(void){
    return to_unlock == 0;
}
