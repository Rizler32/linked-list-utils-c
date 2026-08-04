#ifndef APP_MAT_H_
#define APP_MAT_H_

typedef struct mati_s {
    int** v;
    int n; // numero di righe
    int m; // numero di colonne
} mati_t;

typedef enum mat_side_e {
    MAT_SIDE_LEFT,
    MAT_SIDE_RIGHT,
    MAT_SIDE_TOP,
    MAT_SIDE_BOTTOM
} mat_side_t;

void mati_opposite_side_connection(mati_t* mat, mat_side_t side, int** connection_numbers, int* connection_count);

#endif // APP_MAT_H_
