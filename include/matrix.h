#ifndef MATRIX_H
#define MATRIX_H

#include <stddef.h>
#include <stdio.h>

typedef struct {
    size_t rows;
    size_t cols;
    double *data;   /* row-major, contiguous */
} Matrix;

/* Lifecycle */
Matrix *matrix_create(size_t rows, size_t cols);
void    matrix_free(Matrix *m);
Matrix *matrix_copy(const Matrix *src);

/* Element access */
double  matrix_get(const Matrix *m, size_t i, size_t j);
void    matrix_set(Matrix *m, size_t i, size_t j, double val);

/* Initialization */
void    matrix_fill(Matrix *m, double val);
void    matrix_random(Matrix *m, double min, double max);

/* Arithmetic (all return new matrices; caller must free) */
Matrix *matrix_add(const Matrix *a, const Matrix *b);
Matrix *matrix_subtract(const Matrix *a, const Matrix *b);
Matrix *matrix_scale(const Matrix *m, double scalar);
Matrix *matrix_hadamard(const Matrix *a, const Matrix *b);  /* element-wise multiply */
Matrix *matrix_multiply(const Matrix *a, const Matrix *b);  /* matrix product */
Matrix *matrix_transpose(const Matrix *m);

/* I/O */
void    matrix_print(const Matrix *m);
int     matrix_save(const Matrix *m, const char *path);     /* 0 = success */
Matrix *matrix_load(const char *path);

/* Optional helpers you may want */
double  matrix_sum(const Matrix *m);

#endif /* MATRIX_H */