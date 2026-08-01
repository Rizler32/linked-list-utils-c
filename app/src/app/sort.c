#include "app/sort.h"
#include <stdio.h>

void sort(char* dst, const char* src, int n) {
    // analizza statisticamente il buffer
    int p[256];
    
    for (int i = 0; i < 256; ++i)
        p[i] = 0;
    
    for (int i = 0; i < n; ++i)
        p[src[i]]++;
    
    // ordina il buffer
    for (int i = 0; i < 256; ++i) {
        for (int j = 0; j < p[i]; ++j)
            *dst++ = i;
    }
}
