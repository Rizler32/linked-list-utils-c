#include "app/streets.h"

#include <stdlib.h>
#include <stdio.h>

#define node_empty (node_t){            \
    .next[0] = NULL, .next[1] = NULL,   \
    .prev[0] = NULL, .prev[1] = NULL    \
}

int main(void) {
    printf("Testing streets\n");

    // A → B → D
    //     ↓
    //     C

    // declare nodes
    node_t a, b, c, d, e/*not connected*/;
    
    { // --- CREATE ---
        // init nodes (default)
        a = node_empty;
        b = node_empty;
        c = node_empty;
        d = node_empty;
        e = node_empty;

        // a
        a.next[0] = &b;

        // b
        b.prev[0] = &a;
        b.next[0] = &c;
        b.next[1] = &d;
        
        // c
        c.prev[0] = &b;

        // d
        d.prev[0] = &b;

        // e
        // (not connected)
    }

    { // --- TEST ---
        printf("Testing connections:\n");
        printf("a-b: %s\n", connected(&a, &b) ? "yes" : "no");
        printf("d-a: %s\n", connected(&d, &a) ? "yes" : "no");
        printf("c-d: %s\n", connected(&c, &d) ? "yes" : "no");
        printf("a-e: %s\n", connected(&a, &e) ? "yes" : "no");
    }
    
    return 0;
}
