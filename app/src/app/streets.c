#include "app/streets.h"
#include <stddef.h>

bool connected(node_t* a, node_t* b) {
    if (a == NULL || b == NULL) return false;

    if (connected(a->next[0], b->next[0])) return true;
    if (connected(a->next[0], b->next[1])) return true;
    if (connected(a->next[1], b->next[0])) return true;
    if (connected(a->next[1], b->next[1])) return true;
    
    if (connected(a->next[0], b->prev[0])) return true;
    if (connected(a->next[0], b->prev[1])) return true;
    if (connected(a->next[1], b->prev[0])) return true;
    if (connected(a->next[1], b->prev[1])) return true;
    
    if (connected(a->prev[0], b->next[0])) return true;
    if (connected(a->prev[0], b->next[1])) return true;
    if (connected(a->prev[1], b->next[0])) return true;
    if (connected(a->prev[1], b->next[1])) return true;
    
    if (connected(a->prev[0], b->prev[0])) return true;
    if (connected(a->prev[0], b->prev[1])) return true;
    if (connected(a->prev[1], b->prev[0])) return true;
    if (connected(a->prev[1], b->prev[1])) return true;
}
