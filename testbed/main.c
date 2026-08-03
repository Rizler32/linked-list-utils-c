#include "app/linked_list_3.h"

#include <stdlib.h>
#include <stdio.h>

int main(void) {
    printf("Testing linked list\n");

    // create list
    linked_list_t list;
    linked_list_create(&list);

    // for now, insert manually some nodes
    const int X = 5;
    const int Y = 9;
    const int Z = 7;
    node_t nodes[X][Y][Z];
    
    for (int x = 0; x < X; ++x) {
        for (int y = 0; y < Y; ++y) {
            for (int z = 0; z < Z; ++z) {
                node_t* node = &nodes[x][y][z];
                linked_list_node_init(node, "");
                
                node->next[0] = x + 1 < X ? &nodes[x + 1][y][z] : NULL;
                node->next[1] = y + 1 < Y ? &nodes[x][y + 1][z] : NULL;
                node->next[2] = z + 1 < Z ? &nodes[x][y][z + 1] : NULL;
            }
        }
    }

    list.root = &nodes[0][0][0];
    
    printf("Longest size: %u\n", linked_list_longest_side(&list));
    
    // don't destroy list: it's stack memory
    
    return 0;
}
