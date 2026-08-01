#include "app/sort.h"

void sort(char* dst, const char* src, int n) {
    // analizza statisticamente il buffer
    int p[256];
    for (int i = 0; i < n; ++i)
        p[src[i]]++;

    // ordina il buffer
    dst = malloc(n * sizeof(char));

    for (int i = 0; i < 256; ++i) {
        for (int j = 0; j < p[i]; ++j)
            *dst++ = i;
    }
}
