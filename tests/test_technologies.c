#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "../src/ressources/list.h"
#include "../src/game/technologies.h"
#include <signal.h>
#include "../snow/snow.h"

describe(Tech){
    it("creates a technology with the expected parameters") {
        char* name = "Tech1";
        char* description = "Description de Tech1";
        void (*f)(void) = NULL;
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
    it("handles NULL pointers in free_tech") {
        free_tech(NULL); // Should not crash
    }
    it("handles Tech dependencies correctly") {
        Tech* tech1 = create_tech(15,"Tech1","Description de Tech1",NULL);
        Tech* tech2 = create_tech(20,"Tech2","Description de Tech2",NULL);
        add_dependency(tech1, tech2);
        assert(tech1->sons != NULL, "Tech1 should have at least one son");
        asserteq_ptr(*(Tech**)tech1->sons->data, tech2, "Tech2 should be a son of Tech1");
        asserteq_int(tech2->status, 2, "Tech2 should have its status incremented");
        sci = 15;
        unlock_tech(tech1);
        assert(tech1->status == 0, "Tech1 should be unlocked");
        assert(tech2->status == 1, "Tech2 should have its status decremented but still be locked");
        free_tech(tech1);
        free_tech(tech2);
    }

}

snow_main();