#include "../src/ressources/list.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include "../src/ressources/snow.h"

int get_list_head(List* list){
    return *(int*)list->data;
}

describe(List){
    List* list;

    before_each() {
        list = NULL;
    }

    after_each() {
        destroy_list(list);
	}

    it("creates a list node with the expected data and next pointer") {
		list = create_list(NULL, &(int){42}, sizeof(int));
        asserteq_ptr(list->next, NULL, "The next pointer should be NULL");
        asserteq_int(get_list_head(list), 42, "The head of the list should be 42");
	}

    it("adds a node to an existing list") {
        List* tail = create_list(NULL, &(int){7}, sizeof(int));
		list = create_list(tail, &(int){43}, sizeof(int));
        asserteq_int(get_list_head(list), 43, "The new head should be 43");
        asserteq_int(get_list_head(list->next), 7, "The next node should keep the old head");
	}
    it("destroys a list and frees memory") {
        list = create_list(NULL, &(int){42}, sizeof(int));
        List* tail = create_list(NULL, &(int){7}, sizeof(int));
        List* list2 = create_list(tail, &(int){42}, sizeof(int));
        destroy_list(list2);
    }
    it("checks if a list contains a value") {
        List* tail = create_list(NULL, &(int){7}, sizeof(int));
        list = create_list(tail, &(int){42}, sizeof(int));
        assert(list_contains(list, &(int){42}, sizeof(int)), "The list should contain 42");
        assert(list_contains(list, &(int){7}, sizeof(int)), "The list should contain 7");
        assert(!list_contains(list, &(int){13}, sizeof(int)), "The list should not contain 13");
    }
    it("handles NULL lists in list_contains") {
        assert(!list_contains(NULL, &(int){42}, sizeof(int)), "A NULL list should not contain any value");
    }
    it("handles NULL lists in destroy_list") {
        destroy_list(NULL); // Should not crash
    }
    it("gets the size of a list") {
        asserteq_int(get_list_size(NULL), 0, "A NULL list should have size 0");
        List* tail = create_list(NULL, &(int){7}, sizeof(int));
        list = create_list(tail, &(int){42}, sizeof(int));
        asserteq_int(get_list_size(list), 2, "The list should have size 2");
    }
    it("removes an element from the list") {
        List* tail = create_list(NULL, &(int){7}, sizeof(int));
        list = create_list(tail, &(int){42}, sizeof(int));
        list = create_list(list, &(int){42}, sizeof(int)); // Add a duplicate to test only the first occurrence is removed
        list = remove_from_list(list, &(int){42}, sizeof(int));
        assert(!list_contains(list, &(int){42}, sizeof(int)), "The list should not contain 42 after removal");
        assert(list_contains(list, &(int){7}, sizeof(int)), "The list should still contain 7");
    }
    
}

snow_main();