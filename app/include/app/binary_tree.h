#ifndef APP_BINARY_TREE_H_
#define APP_BINARY_TREE_H_

typedef struct node_s {
    void* data;
    struct node_s* l;
    struct node_s* r;
} node_t;

void preorder(node_t* tree, node_t*** ordered, int* count);
void inorder(node_t* tree, node_t*** ordered, int* count);
void postorder(node_t* tree, node_t*** ordered, int* count);

#endif // APP_BINARY_TREE_H_
