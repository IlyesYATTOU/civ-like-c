#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "../src/ressources/list.h"
#include "../src/game/technologies.h"
#include <signal.h>
#include "../src/ressources/snow.h"
#include "../src/game/game.h"

describe(Tech){
    Game* game;
    before_each() {
        game = calloc(1, sizeof(Game));
        to_unlock = 0;
        game->science_totale= 0;
        game->current_tech = NULL;
    }

    after_each() {
        to_unlock = 0;
        game->science_totale= 0;
        game->current_tech = NULL;
        free(game);
    }

    it("creates a technology with the expected parameters") {
        char* name = "Tech1";
        char* description = "Description de Tech1";
        void (*f)(struct Game*) = NULL;
        int cost = 15;
        Tech* tech = create_tech(cost, name, description, f);
        asserteq_int(tech->cost, cost, "The cost should be set correctly");
        asserteq_str(tech->name, name, "The name should be set correctly");
        asserteq_str(tech->description, description, "The description should be set correctly");
        asserteq_ptr(tech->f, f, "The function pointer should be set correctly");
        asserteq_int(tech->status, 1, "The status should be initialized to 1 (locked)");
        asserteq_ptr(tech->sons, NULL, "The sons list should be initialized to NULL");
        free_tech(tech);
    }
    it("creates a root technology with the expected parameters") {
        Tech* root = create_root();
        asserteq_int(root->cost, 0, "The cost of the root should be 0");
        asserteq_str(root->name, "root", "The name of the root should be 'root'");
        asserteq_str(root->description, "Root technology, you should not see this.", "The description of the root should be 'Root technology, you should not see this.'");
        asserteq_ptr(root->f, NULL, "The function pointer of the root should be NULL");
        asserteq_int(root->status, 0, "The status of the root should be initialized to 0 (unlocked)");
        asserteq_ptr(root->sons, NULL, "The sons list of the root should be initialized to NULL");
        free_tech(root);
    }
    it("getter functions work properly") {
        Tech* tech1 = create_tech(15,"Tech1","Description de Tech1",NULL);
        tech1->status = 2;
        assert(!is_unlockable(tech1),"tech1 should not be unlockable");
        assert(!is_unlocked(tech1),"tech1 should not be unlocked");
        tech1->status = 1;
        assert(is_unlockable(tech1),"tech1 should be unlockable");
        assert(!is_unlocked(tech1),"tech1 should not be unlocked");
        tech1->status = 0;
        assert(!is_unlockable(tech1),"tech1 should not be unlockable (already unlocked)");
        assert(is_unlocked(tech1),"tech1 should be unlocked");
        free_tech(tech1);
    }
    it("handles NULL pointers in free_tech") {
        free_tech(NULL); // Should not crash
    }
    it("handles unlocking technologies correctly") {
        game->science_totale= 0;
        Tech* tech1 = create_tech(15,"Tech1","Description de Tech1",NULL);
        Tech* tech2 = create_tech(20,"Tech2","Description de Tech2",NULL);
        unlock_tech(tech1, game);
        assert(tech1->status == 1, "Tech1 should not have been unlocked");
        asserteq_ptr(tech1, game->current_tech, "Tech1 should be the currently researched tech");
        game->science_totale=10;
        unlock_tech(tech2, game);
        assert(game->science_totale == 5, "The science ressource should have been halved");
        assert(tech1->status == 1, "Tech1 should not have been unlocked");
        assert(tech2->status == 1, "Tech2 should not have been unlocked");
        asserteq_ptr(tech2, game->current_tech, "Tech2 should be the currently researched tech");
        game->science_totale = 20;
        unlock_current_tech(game);
        assert(is_unlocked(tech2), "tech2 should have been unlocked");
        asserteq_ptr(NULL, game->current_tech, "There should be no currently researched tech");
        free_tech(tech1);
        free_tech(tech2);
        game-> current_tech = NULL;
    }
    it("handles Tech dependencies correctly") {
        Tech* tech1 = create_tech(15,"Tech1","Description de Tech1",NULL);
        Tech* tech2 = create_tech(20,"Tech2","Description de Tech2",NULL);
        Tech* tech3 = create_tech(20,"Tech3","Description de Tech3",NULL);
        add_dependency(tech1, tech3);
        add_dependency(tech2, tech3);
        assert(tech1->sons != NULL, "Tech1 should have at least one son");
        asserteq_ptr(*(Tech**)tech1->sons->data, tech3, "Tech3 should be a son of Tech1");
        asserteq_ptr(*(Tech**)tech2->sons->data, tech3, "Tech3 should be a son of Tech2");
        asserteq_int(tech2->status, 1, "Tech2 shouldn't have its status incremented");
        game->science_totale = 15;
        unlock_tech(tech1, game);
        assert(tech1->status == 0, "Tech1 should be unlocked");
        assert(tech3->status == 2, "Tech2 should have its status decremented but still be locked");
        game->science_totale = 20;
        unlock_tech(tech2, game);
        assert(tech2->status == 0, "Tech2 should be unlocked");
        assert(tech3->status == 1, "Tech3 should be unlockable");
        game->science_totale = 20;
        unlock_tech(tech3, game);
        assert(tech3->status == 0, "Tech3 should be unlocked");
        free_tech(tech1);
        free_tech(tech2);
        free_tech(tech3);
    }
    it("handles root Tech dependancies correctly") {
        Tech* root = create_root();
        Tech* tech1 = create_tech(15,"Tech1","Description de Tech1",NULL);
        connect_to_root(tech1,root);
        assert(is_unlockable(tech1), "Tech1 should be unlockable (it is connected to the root of the tree, and will be among the first unlockable technologies)");
        free_tech(root);
        free_tech(tech1);
    }
    it("frees technologies from the root technology properly"){
        Tech* root = create_root();
        Tech* tech1 = create_tech(15,"Tech1","Description de Tech1",NULL);
        Tech* tech2 = create_tech(20,"Tech2","Description de Tech2",NULL);
        Tech* tech3 = create_tech(20,"Tech3","Description de Tech3",NULL);
        connect_to_root(tech1,root);
        connect_to_root(tech2,root);
        add_dependency(tech1,tech3);
        add_dependency(tech2,tech3);
        free_from_root(root); //doesn't crash
    }
    it("Makes the basic technologies unlockable and unlocks them properly") {
        Tech* root = create_root();
        Tech* tech1 = create_tech(15,"Tech1","Description de Tech1",NULL);
        Tech* tech2 = create_tech(20,"Tech2","Description de Tech2",NULL);
        connect_to_root(tech1,root);
        connect_to_root(tech2,root);
        assert(is_unlockable(tech1), "Tech1 should be unlockable (it is connected to the root of the tree, and will be among the first unlockable technologies)");
        assert(is_unlockable(tech2), "Tech2 should be unlockable (it is connected to the root of the tree, and will be among the first unlockable technologies)");
        game->science_totale = 20;
        unlock_tech(tech1, game);
        assert(is_unlocked(tech1), "Tech1 should be unlocked");
        game->science_totale = 20;
        unlock_tech(tech2, game);
        assert(is_unlocked(tech2), "Tech2 should be unlocked");
        free_tech(root);
        free_tech(tech1);
        free_tech(tech2);
    }
    it("handles NULL pointers in unlock_tech") {
        unlock_tech(NULL, game); // Should not crash
    }
    it("grants victory when all technologies are unlocked") {
        Tech* root = create_root();
        Tech* tech1 = create_tech(15,"Tech1","Description de Tech1",NULL);
        connect_to_root(tech1,root);
        asserteq_int(to_unlock, 1, "There should be one technology left to unlock");
        game->science_totale = 20;
        unlock_tech(tech1, game);
        assert(game->status == 1, "The game should be won when all technologies are unlocked");
        free_tech(root);
        free_tech(tech1);
    }

}

snow_main();
