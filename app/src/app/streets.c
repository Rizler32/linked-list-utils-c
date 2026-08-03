#include "app/streets.h"
#include "app/doubly_linked_list.h"
#include <stddef.h>

#include <stdio.h> // DBG

bool _connected(node_t* a, node_t* b, doubly_linked_list_t* ignore) {
    if (a == NULL || b == NULL) return false;
    
    if (doubly_linked_list_contains(ignore, a)) return false;
    
    if (a == b) return true;

    doubly_linked_list_add(ignore, a);

    if (_connected(a->next[0], b, ignore)) return true;
    if (_connected(a->next[1], b, ignore)) return true;
    if (_connected(a->prev[0], b, ignore)) return true;
    if (_connected(a->prev[1], b, ignore)) return true;

    return false;
}

bool connected(node_t* a, node_t* b) {
    doubly_linked_list_t ignore;
    doubly_linked_list_create(&ignore);

    bool r = _connected(a, b, &ignore);
    doubly_linked_list_destroy(&ignore);
    return r;
}
