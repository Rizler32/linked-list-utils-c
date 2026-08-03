#ifndef APP_STREETS_H_
#define APP_STREETS_H_

#include <stdbool.h>

typedef struct node_s node_t;
struct node_s {
    node_t* next[2];
    node_t* prev[2];
};

bool connected(node_t* a, node_t* b);

#endif // APP_STREETS_H_
