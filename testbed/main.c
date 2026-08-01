#include "app/sort.h"

#include <stdlib.h>
#include <stdio.h>

int main(void) {
    printf("Testing Statistical Sort\n");

    const char src[] = {
        1, 2, 4, 3, 2, 4, 5, 5, 5, 5, 2,
        3, 7, 7, 8, 9, 5, 6, 8, 2, 6, 1, 
    };
    const int n = sizeof(src) / sizeof(char);

    char* dst = malloc(n * sizeof(char));

    printf("Original bytes: ");
    for (int i = 0; i < n; ++i)
        printf(" %d,", src[i]);
    printf("\n");
    sort(dst, src, n);

    printf("Sorted bytes: ");
    for (int i = 0; i < n; ++i)
        printf(" %d,", dst[i]);
    printf("\n");

    free(dst);

    return 0;
}
