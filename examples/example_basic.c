#include "matrix.h"
#include <stdio.h>

int main(void) {
    Matrix *a = matrix_create(2, 3);
    matrix_set(a, 0, 0, 1.0);
    matrix_set(a, 0, 1, 2.0);
    matrix_set(a, 0, 2, 3.0);
    matrix_set(a, 1, 0, 4.0);
    matrix_set(a, 1, 1, 5.0);
    matrix_set(a, 1, 2, 6.0);

    printf("Matrix A:\n");
    matrix_print(a);

    Matrix *b = matrix_transpose(a);
    printf("\nTranspose:\n");
    matrix_print(b);

    matrix_free(a);
    matrix_free(b);
    return 0;
}