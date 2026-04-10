#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "../src/game/technologies.h"

#define Test(x) fprintf(stderr,"\x1b[36m" x "\033[0m")
#define TestOK(x) fprintf(stderr, "\033[32m" x "\033[0m")

char* name1 = "Tech1";
char* des1 = "Description de Tech1";
char* name2 = "Tech2";
char* des2 = "Description de Tech2";

void f1(void){
    TestOK("Tech1 débloquée !\n");
}
void f2(void){
    return;
}


void test_create_and_delete_tech(void){
    Test("Création d'une technologie...\n");
    Tech* tech1 = create_tech(15,name1,des1,f1);
    TestOK("OK\n");
    Test("Vérification de ses paramètres...\n");
    assert(tech1->cost ==15);
    assert(strcmp(tech1->name, name1) == 0);
    assert(strcmp(tech1->description, des1) == 0);
    assert(tech1->f == f1);
    assert(tech1->status == 1);
    assert(tech1->sons == NULL);
    TestOK("OK\n");
    Tech* tech2 = create_tech(20,name2,des2,NULL);
    add_dependency(tech1, tech2);
    Test("Vérification de la dépendance entre les technologies...\n");
    assert(tech1->sons != NULL);
    assert(tech1->sons->tech == tech2);
    TestOK("OK\n");
    Test("Débloquage de la technologie...\n");
    sci = 15;
    unlock_tech(tech1);
    assert(tech1->status == 0);
    TestOK("OK\n");
    Test("Vérification du débloquage de la technologie dépendante...\n");
    assert(tech2->status == 1);
    TestOK("OK\n");
    Tech* tech3 = create_tech(30,"Tech3","Description de Tech3",NULL);
    Tech* tech4 = create_tech(40,"Tech4","Description de Tech4",NULL);
    Tech* tech5 = create_tech(50,"Tech5","Description de Tech5",NULL);
    add_dependency(tech3, tech5);
    add_dependency(tech4, tech5);
    unlock_tech(tech3);
    Test("Vérification du non-débloquage d'une technologie si ses dépendances ne sont pas toutes débloquées...\n");
    assert(tech5->status != 1);
    TestOK("OK\n");
    Test("Suppression des technologie.\n");
    free_tech(tech1);
    free_tech(tech2);
    free_tech(tech3);
    free_tech(tech4);
    free_tech(tech5);
    TestOK("OK\n");
}

void test_sci_and_current(void){
    Test("Vérification de la mise en attente d'une technologie dans le cas où elle n'est pas débloquée par manque de science...\n");
    Tech* tech1 = create_tech(15,name1,des1,f2);
    current_tech = NULL;
    sci = 10;
    unlock_tech(tech1);
    assert(sci == 10);
    assert(current_tech == tech1);
    TestOK("OK\n");
    sci = 20;
    Test("Vérification du débloquage de la technologie une fois que le joueur a accumulé assez de science...\n");
    unlock_current_tech();
    assert(tech1->status == 0);
    TestOK("OK\n");
    Test("Vérification de remise à zéro de la science\n");
    assert(sci == 0);
    assert(current_tech == NULL);
    TestOK("OK\n");
    Test("Vérification de la perte de la moitié de la science accumulée si une technologie est déjà sélectionnée...\n");
    sci = 10;
    Tech* tech2 = create_tech(15,"Tech2","Description de Tech2",NULL);
    Tech* tech3 = create_tech(30,"Tech3","Description de Tech3",NULL);
    unlock_tech(tech2);
    unlock_tech(tech3);

    assert(sci == 5);
    assert(current_tech == tech3);
    free_tech(tech1);
    free_tech(tech2);
    free_tech(tech3);
    TestOK("OK\n");
}

void test_tech_victory_and_free_from_root(void){
    Test("Vérification de la condition de victoire...\n");
    to_unlock = 0;
    current_tech = NULL;
    Tech* root = create_root();
    Tech* tech1 = create_tech(15,name1,des1,f2);
    Tech* tech2 = create_tech(20,name2,des2,f2);
    Tech* tech3 = create_tech(30,"Tech3","Description de Tech3",f2);
    assert(to_unlock == 3);
    connect_to_root(tech1,root);
    connect_to_root(tech2,root);
    add_dependency(tech1, tech3);
    add_dependency(tech2, tech3);
    assert(tech_victory()==0);
    assert(to_unlock == 3);
    assert(tech1->status == 1);
    assert(tech2->status == 1);
    assert(tech3->status == 3);
    sci = 15;
    unlock_tech(tech1);
    assert(tech1->status == 0);
    assert(to_unlock == 2);
    assert(tech_victory()==0);
    sci = 20;
    unlock_tech(tech2);
    assert(to_unlock == 1);
    assert(tech_victory()==0);
    sci = 30;
    unlock_tech(tech3);
    assert(to_unlock == 0);
    assert(tech_victory()==1);
    free_from_root(root);
    TestOK("OK\n");
}

int main(){
    Test("Lancement des tests sur les technologies.\n");
    test_create_and_delete_tech();
    test_sci_and_current();
    test_tech_victory_and_free_from_root();
    TestOK("Fin des tests sur les technologies.\n");
    return 0;
}
