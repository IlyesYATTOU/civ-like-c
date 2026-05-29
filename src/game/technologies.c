#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "technologies.h"
#include "../ressources/list.h"
#include "game.h"

TechNode nodes[MAX_TECHS];
int NodeCount = 0;

Tech* current_tech = NULL; //la technologie actuellement sélectionnée dans le menu des technologies. Si aucune technologie n'est sélectionnée, cette variable vaut NULL.
Tech* ecriture = NULL;
Tech* maconnerie = NULL;
Tech* agriculture = NULL;
Tech* irrigation = NULL;
Tech* artisanat = NULL; 
Tech* equitation = NULL;
Tech* commerce = NULL;
Tech* chasse = NULL;

Tech* tech_menu_selected = NULL;

int to_unlock = 0; //initialisation du nombre de technologies restantes à débloquer pour atteindre la victoire. Cette valeur est incrémentée à chaque fois qu'une technologie est créée, et décrémentée à chaque fois qu'une technologie est débloquée. Si cette valeur atteint zéro, le joueur gagne la partie.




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


Tech* create_tech(int cost, char* name, char* des, void (*f)(Game *)){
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
    if(tech == NULL || game == NULL){
        return;
    }
    if(game->current_tech != NULL && game->current_tech != tech && tech->status == 1){
        game->science_totale = game->science_totale / 2; //si une technologie est déjà sélectionnée, on perd la moitié de la science accumulée
        game->current_tech = tech;
    }
    if(tech->cost <= game->science_totale && tech->status == 1){
        game->science_totale = 0;
        tech->status = 0;
        if (tech->f != NULL) {
            tech->f(game); // Exécute l'effet de la technologie débloquée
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
    if(to_unlock == 0){
        game->status = 1; //victoire
    }
}

int is_unlocked(Tech* tech){ 
    if (tech == NULL) {
        return 0;
    }
    return tech->status == 0;
}


void free_tech(Tech* tech){
    if(tech == NULL){
        return;
    }
    destroy_list(tech->sons);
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
    destroy_list(visited);
    destroy_list(to_visit);

}

void unlock_equitation(Game* game){
    for (List* l = game->units; l != NULL; l = l->next) {
        Unit* unit = *(Unit**)l->data;
        if (unit != NULL && unit->ally == 1 && (unit->type == COLON || unit->type == GUERRIER)) {
            unit->pm += 1;
            unit->pm_max += 1;
        }
    }
    return;
}


int tech_victory(void){
    return to_unlock == 0;
}


void default_tech_effect(Game* game){ //effet par défaut d'une technologie, qui ne fait rien
    (void)game; //pour éviter un warning de variable non utilisée
    return;
}


void InitTech(Tech* t) {
    nodes[NodeCount].tech = t;
    nodes[NodeCount].depth = 0;
    nodes[NodeCount].posY = 0;
    nodes[NodeCount].visited = 0;
    NodeCount++;
}

TechNode* FindNode(Tech* t);

Tech* init_tech_tree(void) {
    Tech* root = create_root();
    InitTech(root);

    // Initialisation des technologies
    chasse = create_tech(50, "Chasse", "+1 Nourriture sur les tuiles Foret", default_tech_effect);
    InitTech(chasse);
    agriculture = create_tech(60, "Agriculture", "+10% Nourriture dans toutes les villes", default_tech_effect);
    InitTech(agriculture);
    artisanat = create_tech(70, "Artisanat", "Debloque Guerrier, +10% Production", default_tech_effect);
    InitTech(artisanat);
    ecriture = create_tech(80, "Ecriture", "Debloque Bibliotheque, +10% Science", default_tech_effect);
    InitTech(ecriture);
    equitation = create_tech(100, "Equitation", "+1 PM a toutes les unites terrestres", unlock_equitation);
    InitTech(equitation);

    irrigation = create_tech(90, "Irrigation", "+20% Nourriture supplementaire", default_tech_effect);
    InitTech(irrigation);
    maconnerie = create_tech(100, "Maconnerie", "Debloque Muraille", default_tech_effect);
    InitTech(maconnerie);
    commerce = create_tech(90, "Commerce", "Debloque Marche, +10% Or", default_tech_effect);
    InitTech(commerce);

    // Connexions à la racine
    connect_to_root(chasse, root);
    connect_to_root(agriculture, root);
    connect_to_root(artisanat, root);
    connect_to_root(ecriture, root);
    connect_to_root(equitation, root);

    // Ajout des dépendances
    add_dependency(agriculture, irrigation);
    add_dependency(artisanat, maconnerie);
    add_dependency(artisanat, commerce);
    add_dependency(ecriture, commerce);

    // Attribution de depth et posY cohérents
    FindNode(root)->depth = 0;
    FindNode(root)->posY = 2;

    FindNode(chasse)->depth = 1;
    FindNode(chasse)->posY = 0;

    FindNode(agriculture)->depth = 1;
    FindNode(agriculture)->posY = 1;

    FindNode(irrigation)->depth = 2;
    FindNode(irrigation)->posY = 1;

    FindNode(artisanat)->depth = 1;
    FindNode(artisanat)->posY = 2;

    FindNode(maconnerie)->depth = 2;
    FindNode(maconnerie)->posY = 2;

    FindNode(ecriture)->depth = 1;
    FindNode(ecriture)->posY = 3;

    FindNode(commerce)->depth = 2;
    FindNode(commerce)->posY = 3;

    FindNode(equitation)->depth = 1;
    FindNode(equitation)->posY = 4;

    return root;
}

TechNode* FindNode(Tech* t) {
    for (int i = 0; i < NodeCount; i++) {
        if (nodes[i].tech == t) {
            return &nodes[i];
        }
    }
    return NULL;
}


int save_tech_progress(void){
    int progress = 0;
    for (int i = 0; i < NodeCount; i++) {
        if(nodes[i].tech->status == 0){ //si la technologie est débloquée
            progress |= (1 << i); //on met le i-ème bit de progress à 1
        }
    }
    return progress;
}

int load_tech_progress(Game* game, int progress) {
    for (int i = 0; i < NodeCount; i++) {
        if (progress & (1 << i)) { // Si le i-ème bit de progress est à 1, la technologie est débloquée
            game->science_totale = 200; // Donne suffisamment de science pour débloquer la technologie
            unlock_tech(nodes[i].tech, game);
        }
    }
    return 1; // Succès du chargement de la progression des technologies
}

int get_node_index(Tech* tech) {
    for (int i = 0; i < NodeCount; i++) {
        if (nodes[i].tech == tech) {
            return i;
        }
    }
    return -1; // Retourne -1 si la technologie n'est pas trouvée
}






// void ComputeDepth(Tech* tech, int depth) { //calcule la profondeur de chaque technologie. Ancien travail
//     if (!tech) {
//         return;
//     }
//     TechNode* node = FindNode(tech);
//     if (node == NULL) {return;}
//     if (node->visited && node->depth >= depth) { //pas exactement une visite, mais plutôt une mise à jour de la profondeur d'une technologie déjà rencontrée, si on a trouvé un chemin plus court pour y accéder
//         node->depth = depth; //on met à jour la profondeur de la technologie
//     } else if (node->visited) {//si la technologie a déjà été visitée et que la profondeur actuelle n'est pas meilleure que celle déjà enregistrée, on ne fait rien
//         return;
//     } else {
//         node->depth = depth;//si la technologie n'a pas encore été visitée, on enregistre sa profondeur
//         node->visited = 1;//on marque la technologie comme visitée
//     }
//     List* s = tech->sons;
//     while (s) {
//         ComputeDepth(s->tech, depth + 1); 
//         s = s->next; //on parcourt les fils de la technologie courante
//     }
// }


// void ComputeYPos(Tech* tech, int* currentY) {
//     if (!tech) return;

//     TechNode* node = FindNode(tech);
//     if (!node) return;


//     // si feuille
//     if (tech->sons == NULL) {
//         node->posY = (*currentY);
//         (*currentY) += 3;
//         return;
//     }

//     int first = -1;
//     int last = -1;

//     for (List* s = tech->sons; s; s = s->next) {
//         TechNode* child = FindNode(s->tech);
//         ComputeYPos(s->tech, currentY);

//         if (first == -1) first = child->posY;
//         last = child->posY;
//     }

//     node->posY = (first + last) / 2;
// }
