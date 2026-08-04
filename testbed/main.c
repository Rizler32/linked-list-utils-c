#include "app/binary_tree.h"

#include <stddef.h>
#include <stdio.h>

#define leaf(_data) (node_t) { .data = (_data), .l = NULL, .r = NULL }

int main(void) {
    printf("Testing binary tree\n");

    //         A
    //       /   \
    //      B     C
    //     / \   / \
    //    D   E F   G

    // create nodes
    node_t a, b, c, d, e, f, g;

    { // init nodes
        // a
        a.data = "A";
        a.l = &b;
        a.r = &c;

        // b
        b.data = "B";
        b.l = &d;
        b.r = &e;

        // c
        c.data = "C";
        c.l = &f;
        c.r = &g;

        // d - e - f - g
        d = leaf("D");
        e = leaf("E");
        f = leaf("F");
        g = leaf("G");
    }

    // in-order
    node_t** in;
    int in_count;
    inorder(&a, &in, &in_count);

    // pre-order
    node_t** pre;
    int pre_count;
    preorder(&a, &pre, &pre_count);

    // post-order
    node_t** post;
    int post_count;
    postorder(&a, &post, &post_count);

    /* --- PRINT RESULTS --- */

    // in-order
    printf("\nIn-ordered:\n");
    for (int i = 0; i < in_count; ++i)
        printf("  %s,", (const char**)in[i]->data);
    printf("\n");

    // pre-order
    printf("\nPre-ordered:\n");
    for (int i = 0; i < pre_count; ++i)
        printf("  %s,", (const char**)pre[i]->data);
    printf("\n");

    // post-order
    printf("\nPost-ordered:\n");
    for (int i = 0; i < post_count; ++i)
        printf("  %s,", (const char**)post[i]->data);
    printf("\n");
    
    return 0;
}
