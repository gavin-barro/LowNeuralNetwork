#include "matrix.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

Matrix *matrix_create(size_t rows, size_t cols) {
    if (rows == 0 || cols == 0) return NULL;

    Matrix *m = malloc(sizeof(Matrix));
    if (!m) return NULL;

    m->rows = rows;
    m->cols = cols;
    m->data = calloc(rows * cols, sizeof(double));
    if (!m->data) {
        free(m);
        return NULL;
    }
    return m;
}

void matrix_free(Matrix *m) {
    if (!m) return;
    free(m->data);
    free(m);
}

double matrix_get(const Matrix *m, size_t i, size_t j) {
    if (!m || i >= m->rows || j >= m->cols) return 0.0;  /* or assert in debug */
    return m->data[i * m->cols + j];
}

void matrix_set(Matrix *m, size_t i, size_t j, double val) {
    if (!m || i >= m->rows || j >= m->cols) return;
    m->data[i * m->cols + j] = val;
}

void matrix_fill(Matrix *m, double val) {
    if (!m) return;
    for (size_t i = 0; i < m->rows * m->cols; i++) {
        m->data[i] = val;
    }
}

/* TODO: implement the rest */
Matrix *matrix_copy(const Matrix *src) {
    /* your code */
    return NULL;
}

void matrix_random(Matrix *m, double min, double max) {
    /* your code – remember to seed rand() once somewhere */
}

Matrix *matrix_add(const Matrix *a, const Matrix *b) {
    /* your code */
    return NULL;
}

/* ... continue for subtract, scale, hadamard, multiply, transpose, print, save, load */
