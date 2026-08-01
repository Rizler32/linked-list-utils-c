#include "app/doubly_linked_list.h"

#include <stdlib.h>
#include <stdio.h>

static void _print_list_content(doubly_linked_list_t* list);

int main(void) {
    printf("Testing linked list\n");

    // create list
    doubly_linked_list_t list;
    doubly_linked_list_create(&list);

    // insert nodes
    doubly_linked_list_add(&list, "first");
    doubly_linked_list_add(&list, "second");
    doubly_linked_list_add(&list, "third");

    printf("List content:\n");
    _print_list_content(&list);

    // insert
    doubly_linked_list_insert(&list, 1, "inserted after first");

    printf("List content after insertion:\n");
    _print_list_content(&list);

    // get node
    dnode_t* node = doubly_linked_list_get(&list, 2);
    printf("Retrieved node (it should be 'second') : %s\n", node->information);

    // remove node
    doubly_linked_list_remove(&list, 2);
    
    printf("List content after removal (it should be 'first', 'inserted after first', 'third'): \n");
    _print_list_content(&list);

    // add first
    doubly_linked_list_addf(&list, "added first");
    
    printf("List content after adding first:\n");
    _print_list_content(&list);

    // destroy list
    doubly_linked_list_destroy(&list);
    
    return 0;
}

static void _print_list_content(doubly_linked_list_t* list) {
    dnode_t* cur = list->root;

    while (cur) {
        printf("  %s\n", cur->information);
        cur = cur->next;
    }
}
