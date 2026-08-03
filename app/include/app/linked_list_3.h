#ifndef APP_LINKED_LIST_H_
#define APP_LINKED_LIST_H_

typedef struct node_s {
    const char* information;
    struct node_s* next[3];
} node_t;

typedef struct linked_list_s {
    node_t* root;
} linked_list_t;

typedef struct node_index_s {
    int x;
    int y;
    int z;
} node_index_t;

typedef enum node_move_e {
    NODE_MOVE_X,
    NODE_MOVE_Y,
    NODE_MOVE_Z
} node_move_t;

void linked_list_create(linked_list_t* list);
void linked_list_destroy(linked_list_t* list);

node_t* linked_list_get(linked_list_t* list, node_index_t index);

void linked_list_insert(linked_list_t* list, node_index_t index, const char* information, node_move_t move);
void linked_list_remove(linked_list_t* list, node_index_t index);

int linked_list_longest_side(linked_list_t* list);

#define linked_list_set(list, index, _information)                  \
    do {                                                            \
        linked_list_get(list, index)->information = _information;   \
    } while (0)

#define linked_list_node_init(node, _information)   \
    do {                                            \
        (node)->information = _information;         \
        (node)->next[0] = NULL;                     \
        (node)->next[1] = NULL;                     \
        (node)->next[2] = NULL;                     \
    } while (0)

#endif // APP_LINKED_LIST_H_
