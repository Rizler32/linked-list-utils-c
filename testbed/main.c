#include "app/mat.h"

#include <stdlib.h>
#include <stdio.h>

int main(void) {
    printf("Testing matrix\n");

    // crea matrice
    mati_t mat;

    enum { N = 4, M = 4 };

    mat.n = N; mat.m = M;

    int init[N][M] = {
        { 1, 5, 1, 7 },
        { 1, 5, 7, 1 },
        { 7, 7, 5, 1 },
        { 6, 5, 7, 1 },
    };
    
    // allocazione dinamica come int**
    int** v = malloc(sizeof(int*) * N);
    if (!v) {
        fprintf(stderr, "Out of memory\n");
        return 1;
    }
    for (int i = 0; i < N; ++i) {
        v[i] = malloc(sizeof(int) * M);
        
        // copia i valori dalla tabella di inizializzazione
        for (int j = 0; j < M; ++j) {
            v[i][j] = init[i][j];
        }
    }

    // assegna alla struct
    mat.v = v;
    
    // test mati_opposite_side_connection
    int* connections;
    int count;
    mati_opposite_side_connection(&mat, MAT_SIDE_LEFT, &connections, &count);
    
    // print risultati
    printf("Matrix connections:\n");
    for (int i = 0; i < count; ++i) {
        printf("  %i,\n", connections[i]);
    }
    
    return 0;
}
