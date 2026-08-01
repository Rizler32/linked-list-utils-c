#include "app/linked_list_3.h"

#include <stdlib.h>
#include <stdio.h>

int main(void) {
    printf("Testing linked list\n");

    // create list
    linked_list_t list;
    linked_list_create(&list);

    // for now, insert manually some nodes
    list.root = malloc(sizeof(node_t));
    linked_list_node_init(list.root, "0 0 0");

    list.root->next[0] = malloc(sizeof(node_t));
    linked_list_node_init(list.root->next[0], "1 0 0");

    // get the root node
    node_t* root_node = linked_list_get(&list, (node_index_t){0, 0, 0});
    printf("Root node information: %s\n", root_node->information);

    // get the child node
    node_t* child_node = linked_list_get(&list, (node_index_t){1, 0, 0});
    printf("Child node information: %s\n", child_node->information);

    // change the information of the child node using linked_list_set
    linked_list_set(&list, ((node_index_t){1, 0, 0}), "1 0 0 - after set");
    child_node = linked_list_get(&list, (node_index_t){1, 0, 0});
    printf("Updated child node information: %s\n", child_node->information);

    // destroy list
    linked_list_destroy(&list);
    
    return 0;
}
