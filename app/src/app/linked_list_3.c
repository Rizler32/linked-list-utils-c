#include "app/linked_list_3.h"

#include <stdlib.h>
#include <string.h>

void linked_list_create(linked_list_t* list) {
    list->root = NULL;
}

static void _linked_list_destroy_node(node_t* node) {
    if (node == NULL) return;

    for (int i = 0; i < 3; ++i)
        _linked_list_destroy_node(node->next[i]);

    free(node);
}

void linked_list_destroy(linked_list_t* list) {
    _linked_list_destroy_node(list->root);
    list->root = NULL;
}

node_t* linked_list_get(linked_list_t* list, node_index_t index) {
    node_t* cur = list->root;

    for (int i = 0; i < index.x; ++i)
        cur = cur->next[0];

    for (int i = 0; i < index.y; ++i)
        cur = cur->next[1];
    
    for (int i = 0; i < index.z; ++i)
        cur = cur->next[2];

    return cur;
}

/**
 * _linked_list_move_node_x:
 * Moves a node in the linked list along the X axis.
 */
void _linked_list_move_node_x(linked_list_t* list, node_index_t index, node_t* new_node) {
    node_t* old_node = linked_list_get(list, index);

    // every single node has, beyond the x child, also a y and z child. So we need to move those children to the new node.
    // TODO implement this function
}

void linked_list_insert(linked_list_t* list, node_index_t index, const char* information, node_move_t move) {
    node_t* new_node = malloc(sizeof(node_t));
    linked_list_node_init(new_node, information);

    switch (move) {
        case NODE_MOVE_X:
            _linked_list_move_node_x(list, index, new_node);
            break;
        case NODE_MOVE_Y:
            // TODO
            break;
        case NODE_MOVE_Z:
            // TODO
            break;
    }
}

void linked_list_remove(linked_list_t* list, node_index_t index) {
    // TODO
}

int linked_list_longest_side(linked_list_t* list) {
    node_t* cur = list->root;

    int x = 0;
    
    while (cur) {
        cur = cur->next[0];
        x++;
    }
    cur = list->root;

    int y = 0;

    while (cur) {
        cur = cur->next[1];
        y++;
    }
    cur = list->root;

    x = x > y ? x : y;
    y = 0;
    
    while (cur) {
        cur = cur->next[2];
        y++;
    }

    return x > y ? x : y;
}
