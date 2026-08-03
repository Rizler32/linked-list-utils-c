#ifndef APP_DOUBLY_LINKED_LIST_H_
#define APP_DOUBLY_LINKED_LIST_H_

#include <stdbool.h>

typedef struct dnode_s {
    void* information;
    struct dnode_s* next;
    struct dnode_s* prev;
} dnode_t;

typedef struct doubly_linked_list_s {
    dnode_t* root;
} doubly_linked_list_t;

void doubly_linked_list_create(doubly_linked_list_t* list);
void doubly_linked_list_destroy(doubly_linked_list_t* list);
void doubly_linked_list_clone(doubly_linked_list_t* dest, doubly_linked_list_t* src);

dnode_t* doubly_linked_list_get(doubly_linked_list_t* list, int index);
void doubly_linked_list_add(doubly_linked_list_t* list, void* information);
void doubly_linked_list_addf(doubly_linked_list_t* list, void* information);
void doubly_linked_list_insert(doubly_linked_list_t* list, int index, void* information);
void doubly_linked_list_remove(doubly_linked_list_t* list, int index);

bool doubly_linked_list_contains(doubly_linked_list_t* list, void* information);

#define doubly_linked_list_set(list, index, _information)                   \
    do {                                                                    \
        doubly_linked_list_get(list, index)->information = _information;    \
    } while (0)

#define doubly_linked_list_node_init(node, _information)    \
    do {                                                    \
        (node)->information = _information;                 \
        (node)->next = NULL;                                \
        (node)->prev = NULL;                                \
    } while (0)

#endif // APP_DOUBLY_LINKED_LIST_H_
