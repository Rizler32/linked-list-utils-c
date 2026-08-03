#include "app/doubly_linked_list.h"

#include <stdlib.h>
#include <string.h>

void doubly_linked_list_create(doubly_linked_list_t* list) {
    list->root = NULL;
}

void doubly_linked_list_destroy(doubly_linked_list_t* list) {
    dnode_t* cur = list->root;
    while (cur) {
        dnode_t* next = cur->next;
        free(cur);
        cur = next;
    }

    list->root = NULL;
}

void doubly_linked_list_clone(doubly_linked_list_t* dest, doubly_linked_list_t* src) {
    dest->root = NULL;

    dnode_t* scur = src->root;
    dnode_t* dcur = dest->root;
    while (scur) {
        dcur = malloc(sizeof(dnode_t));

        dcur->next = scur->next;
        dcur->prev = scur->prev;
        dcur->information = scur->information;

        scur = scur->next;
    }
}

dnode_t* doubly_linked_list_get(doubly_linked_list_t* list, int index) {
    dnode_t* cur = list->root;

    for (int i = 0; cur && i < index; ++i)
        cur = cur->next;

    return cur;
}

void doubly_linked_list_add(doubly_linked_list_t* list, void* information) {
    dnode_t* cur = list->root;

    dnode_t* new = malloc(sizeof(dnode_t));
    new->information = information;
    new->next = NULL;

    // if the list is empty, set the root to the new node and return
    if (!cur) {
        list->root = new;
        list->root->prev = NULL;
        return;
    }
    
    while (cur->next)
        cur = cur->next;

    new->prev = cur;
    cur->next = new;
}

void doubly_linked_list_addf(doubly_linked_list_t* list, void* information) {
    dnode_t* new = malloc(sizeof(dnode_t));
    new->information = information;
    new->prev = NULL;

    // if the list is empty, set the root to the new node and return
    if (!list->root) {
        list->root = new;
        new->next = NULL;
        return;
    }

    new->next = list->root;
    list->root->prev = new;
    list->root = new;
}

void doubly_linked_list_insert(doubly_linked_list_t* list, int index, void* information) {
    dnode_t* cur = list->root;
    if (!cur) {
        list->root = malloc(sizeof(dnode_t));
        list->root->information = information;
        list->root->next = NULL;
        list->root->prev = NULL;
        return;
    }

    for (int i = 1; i < index; ++i)
        cur = cur->next;

    // refresh new node's prev and next's fields
    dnode_t* temp = cur->next;
    dnode_t* new = malloc(sizeof(dnode_t));

    cur->next = new;
    
    // check if we aren't inserting at the end of the list
    if (temp)
        temp->prev = new;

    // set new node fields
    new->information = information;
    new->next = temp;
    new->prev = cur;
}

void doubly_linked_list_remove(doubly_linked_list_t* list, int index) {
    dnode_t* cur = list->root;

    for (int i = 1; i < index; ++i)
        cur = cur->next;

    // refresh fields
    dnode_t* temp = cur->next->next;
    free(cur->next);
    cur->next = temp;
}

bool doubly_linked_list_contains(doubly_linked_list_t* list, void* information) {
    dnode_t* cur = list->root;

    while (cur) {
        if (cur->information == information) return true;
        cur = cur->next;
    }

    return false;
}
