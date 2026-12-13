
#ifndef MATRICE_OPERATIONS_H
#define MATRICE_OPERATIONS_H

void multiply_matrices2_to_2(float first[][2], float second[][2], float result[][2], int r1, int c1, int r2, int c2);


void multiply_matrices_2_to_1(float first[][2], float second[][1], float result[][1], int r1, int c1, int r2, int c2);


void multiply_matrices1_to_1(float first[][1], float second[][1], float result[][1], int r1, int c1, int r2, int c2);


void multiply_matrices_21_to_11(float first[][1], float second[][2], float result[][2], int r1, int c1, int r2, int c2);


void multiply_matrice_on_scalar_2dim(float matrice[][2], float scalar, float result[][2], int r1, int c1);


void multiply_matrice_on_scalar_1dim(float matrice[][1], float scalar, float result[][1], int r1, int c1);


void add_matrice_on_scalar_2dim(float matrice[][2], float scalar, float result[][2], int r1, int c1);


void add_matrice_on_scalar_1dim(float matrice[][1], float scalar, float result[][1], int r1, int c1);


void minus_matrices_to_two(float first[][2], float second[][2], float result[][2], int r1, int c1);


void add_matrices_to_one(float first[][1], float second[][1], float result[][1], int r1, int c1);


void transpose_matrix2_2(float origin[][2], float transpose[][2], int r, int c);


void transpose_matrix2_1(float origin[][2], float transpose[][1], int r, int c);


void transpose_matrix1_2(float origin[][1], float transpose[][2], int r, int c);


void inverted_matrix2_2(float origin[][2], float inverted[][2], int r, int c );


void inverted_matrix2_1(float origin[][1], float inverted[][1], int r, int c );


#endif //MATRICE_OPERATIONS_H