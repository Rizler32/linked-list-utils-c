#include "app/binary_tree.h"
#include <stdlib.h>

static void _order(node_t* node, node_t** ordered,
                   int* capacity, int* used_mem,
                   void (*order_callback)(node_t* node, node_t** ordered,
                                          int* capacity, int* used_mem));

static inline void _preorder(node_t* node, node_t** ordered, int* capacity, int* used_mem);
static inline void _inorder(node_t* node, node_t** ordered, int* capacity, int* used_mem);
static inline void _postorder(node_t* node, node_t** ordered, int* capacity, int* used_mem);

void preorder(node_t* tree, node_t** ordered, int* count) {
    *count = 0;
    _preorder(tree, ordered, 0, 0);
}

void inorder(node_t* tree, node_t** ordered, int* count) {
    *count = 0;
    _inorder(tree, ordered, 0, 0);
}

void postorder(node_t* tree, node_t** ordered, int* count) {
    *count = 0;
    _postorder(tree, ordered, 0, 0);
}

static void _order(node_t* node, node_t** ordered,
                   int* capacity, int* used_mem,
                   void (*order_callback)(node_t* node, node_t** ordered,
                                          int* capacity, int* used_mem)) {
    if ((*capacity - *used_mem) < 3) {
        int new_capacity = *capacity * 2;
        node_t* new = realloc(*ordered, new_capacity * sizeof(node_t));
        *ordered = new;
        *capacity = new_capacity;
    }
    
    if (node == NULL) return;

    (*used_mem)++;
    order_callback(node, ordered, capacity, used_mem);
}

static inline void _inorder(node_t* node, node_t** ordered, int* capacity, int* used_mem) {
    _order(node->l, ordered, capacity, used_mem, _inorder);
    *ordered[*used_mem - 1] = *node;
    _order(node->r, ordered, capacity, used_mem, _inorder);
}

static inline void _preorder(node_t* node, node_t** ordered, int* capacity, int* used_mem) {
    _order(NULL, ordered, capacity, used_mem, NULL); // allocate the buffer, because otherwise it's segfault
    
    *ordered[*used_mem - 1] = *node;
    _order(node->l, ordered, capacity, used_mem, _inorder);
    _order(node->r, ordered, capacity, used_mem, _inorder);
}

static inline void _postorder(node_t* node, node_t** ordered, int* capacity, int* used_mem) {
    _order(node->l, ordered, capacity, used_mem, _inorder);
    _order(node->r, ordered, capacity, used_mem, _inorder);
    *ordered[*used_mem - 1] = *node;
}
