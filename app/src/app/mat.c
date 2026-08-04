#include "app/mat.h"

#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>

/* NOTE accepts only RIGHT and BOTTOM arrival sides */
static bool _connected(mati_t* mat, mat_side_t arrival_side, int x, int in, int im, bool** ignore);

void mati_opposite_side_connection(mati_t* mat, mat_side_t side, int** connection_numbers, int* connection_count) {
    switch (side) {
    case MAT_SIDE_LEFT:
    case MAT_SIDE_RIGHT:
        *connection_numbers = malloc(mat->m * sizeof(int)); // biggest case
        int count = 0;

        bool** ignore = malloc(mat->n * sizeof(bool*));
        for (int i = 0; i < mat->m; ++i)
            ignore[i] = malloc(mat->m * sizeof(bool));
        
        for (int i = 0; i < mat->m; ++i) {
            for (int j = 0; j < mat->n; ++j) {
                for (int k = 0; k < mat->m; ++k) {
                    ignore[j][k] = false;
                }
            }

            if (_connected(mat, MAT_SIDE_RIGHT, mat->v[0][i], 0, i, ignore)) (*connection_numbers)[count++] = mat->v[0][i];
        }

        for (int i = 0; i < mat->m; ++i)
            free(ignore[i]);
        free(ignore);

        int* new = realloc(*connection_numbers, count * sizeof(int));
        *connection_numbers = new;
        *connection_count = count;
        
        break;
    case MAT_SIDE_TOP:
    case MAT_SIDE_BOTTOM:
        // TODO
        break;
    default:
        *connection_numbers = NULL;
        *connection_count = 0;
        return;
    }
}

#include <stdio.h> // DBG

static bool _connected(mati_t* mat, mat_side_t arrival_side, int x, int in, int im, bool** ignore) {
    if ((in < 0 || in >= mat->n) || (im < 0 || im >= mat->m)) return false;
    if (ignore[in][im]) return false;

    printf("  [%u][%u]: %i, x=%i\n", in, im, mat->v[in][im], x);
    
    ignore[in][im] = true;

    if ((((arrival_side == MAT_SIDE_RIGHT) &&
          (in == mat->n - 1)) ||
         ((arrival_side == MAT_SIDE_BOTTOM) &&
          (im == mat->m - 1))) &&
        (mat->v[in][im] == x))
        return true;

    if (_connected(mat, arrival_side, x, in + 1, im + 1, ignore)) return true;
    if (_connected(mat, arrival_side, x, in + 1, im - 1, ignore)) return true;
    if (_connected(mat, arrival_side, x, in - 1, im + 1, ignore)) return true;
    if (_connected(mat, arrival_side, x, in - 1, im - 1, ignore)) return true;

    if (_connected(mat, arrival_side, x, in + 1, im, ignore)) return true;
    if (_connected(mat, arrival_side, x, in - 1, im, ignore)) return true;
    if (_connected(mat, arrival_side, x, in, im + 1, ignore)) return true;
    if (_connected(mat, arrival_side, x, in, im - 1, ignore)) return true;
       
    return false;
}
