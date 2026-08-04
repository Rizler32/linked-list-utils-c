#include "app/binary_tree.h"
#include <stdlib.h>

static inline void _ensure_capacity(int* capacity, int used_mem, node_t*** buf);
static inline void _fix_capacity(node_t*** buf, int old, int new);

static void _preorder(node_t* node, node_t*** ordered, int* count, int* capacity, int* used_mem);
static void _inorder(node_t* node, node_t*** ordered, int* count, int* capacity, int* used_mem);
static void _postorder(node_t* node, node_t*** ordered, int* count, int* capacity, int* used_mem);

void preorder(node_t* tree, node_t*** ordered, int* count) {
    *ordered = NULL;
    *count = 0;

    int capacity = 0;
    int used_mem = 0;
    _preorder(tree, ordered, count, &capacity, &used_mem);

    _fix_capacity(ordered, capacity, *count);
}

void inorder(node_t* tree, node_t*** ordered, int* count) {
    *ordered = NULL;
    *count = 0;

    int capacity = 0;
    int used_mem = 0;
    _inorder(tree, ordered, count, &capacity, &used_mem);

    _fix_capacity(ordered, capacity, *count);
}

void postorder(node_t* tree, node_t*** ordered, int* count) {
    *ordered = NULL;
    *count = 0;

    int capacity = 0;
    int used_mem = 0;
    _postorder(tree, ordered, count, &capacity, &used_mem);

    _fix_capacity(ordered, capacity, *count);
}

static inline void _ensure_capacity(int* capacity, int used_mem, node_t*** buf) {
    int remaining = *capacity - used_mem;
    if (remaining < 2) {
        int new_capacity = (remaining > 0) ? (*capacity * 2) : 16;
        node_t** new = realloc(*buf, new_capacity * sizeof(node_t*));
        *buf = new;
        *capacity = new_capacity;
    }
}

static inline void _fix_capacity(node_t*** buf, int old, int new) {
    if (old != new) {
        node_t** new_buf = realloc(*buf, new * sizeof(node_t*));
        *buf = new_buf;
    }
}

static void _preorder(node_t* node, node_t*** ordered, int* count, int* capacity, int* used_mem) {
    if (!node) return;
    _ensure_capacity(capacity, *used_mem, ordered);

    (*used_mem)++;

    (*ordered)[(*count)++] = node;
    _preorder(node->l, ordered, count, capacity, used_mem);
    _preorder(node->r, ordered, count, capacity, used_mem);
}

static void _inorder(node_t* node, node_t*** ordered, int* count, int* capacity, int* used_mem) {
    if (!node) return;
    _ensure_capacity(capacity, *used_mem, ordered);

    (*used_mem)++;

    _inorder(node->l, ordered, count, capacity, used_mem);
    (*ordered)[(*count)++] = node;
    _inorder(node->r, ordered, count, capacity, used_mem);
}

static void _postorder(node_t* node, node_t*** ordered, int* count, int* capacity, int* used_mem) {
    if (!node) return;
    _ensure_capacity(capacity, *used_mem, ordered);

    (*used_mem)++;

    _postorder(node->l, ordered, count, capacity, used_mem);
    _postorder(node->r, ordered, count, capacity, used_mem);
    (*ordered)[(*count)++] = node;
}
