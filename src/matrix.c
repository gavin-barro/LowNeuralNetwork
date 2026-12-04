#include "matrix.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdint.h>
#include <assert.h>

// LIFECYCLE

/*
 * matrix_create
 * Allocates a new Matrix on the heap and a zero-initialized data array.
 * 
 * Returns: Pointer to the new Matrix, or NULL if allocation fails
 *          or if rows == 0 or cols == 0.
 * Ownership: Caller must free the returned Matrix with matrix_free().
 */
Matrix *matrix_create(size_t rows, size_t cols) {
    if (rows == 0 || cols == 0)
        return NULL;

    // Prevent element count overflow
    if (rows > SIZE_MAX / cols)
        return NULL;

    size_t count = rows * cols;

    // Prevent allocation size overflow
    if (count > SIZE_MAX / sizeof(double))
        return NULL;

    Matrix *m = malloc(sizeof(Matrix));
    if (!m)
        return NULL;

    m->rows = rows;
    m->cols = cols;
    m->data = calloc(count, sizeof(double));

    if (!m->data) {
        free(m);
        return NULL;
    }

    return m;
}

/*
 * matrix_free
 * Frees a Matrix and its data array.
 * Safe to call with NULL (does nothing).
 */
void matrix_free(Matrix *m) {
    if (!m)
        return;
    free(m->data);
    free(m);
}

/*
 * matrix_copy
 * Creates a deep copy of the source matrix (new allocation + copied data).
 *
 * Returns: New Matrix with identical contents, or NULL on failure
 *          (NULL input or allocation failure).
 * Ownership: Caller must free the returned Matrix.
 */
Matrix *matrix_copy(const Matrix *src) {
    if (!src) {
        return NULL;
    }

    Matrix* copy = matrix_create(src->rows, src->cols);

    if (!copy) {
        return NULL;
    }

    // Loop through every element
    //      Copy the source element into the new matrix
    size_t size = src->cols * src->rows;
    for (size_t i = 0; i < size; i++) {
        copy->data[i] = src->data[i];
    }

    return copy;
}


// ELEMENT ACCESS

/*
 * matrix_get
 * Returns the value at row i, column j.
 * If the matrix is NULL or indices are out of bounds, returns 0.0.
 */
double matrix_get(const Matrix *m, size_t i, size_t j) {
    if (!m || i >= m->rows || j >= m->cols)
        return 0.0;
    return m->data[i * m->cols + j];
}

/*
 * matrix_set
 * Sets the value at row i, column j.
 * Does nothing if the matrix is NULL or indices are out of bounds.
 */
void matrix_set(Matrix *m, size_t i, size_t j, double val) {
    if (!m || i >= m->rows || j >= m->cols)
        return;
    m->data[i * m->cols + j] = val;
}


// INITIALIZATION

/*
 * matrix_fill
 * Sets every element in the matrix to the given value.
 * Does nothing if m is NULL.
 */
void matrix_fill(Matrix *m, double val) {
    if (!m)
        return;
    for (size_t i = 0; i < m->rows * m->cols; i++) {
        m->data[i] = val;
    }
}

/*
 * matrix_random
 * Fills the matrix with uniform random values in the range [min, max].
 * Does nothing if m is NULL.
 *
 * Note: Call srand() once in your program before using this.
 */
void matrix_random(Matrix *m, double min, double max) {
    if (max < min || !m) {
        return;
    }

    size_t size = m->rows * m->cols;
    for (size_t i = 0; i < size; i++) {
        // "new number" = random number in the bounds
        m->data[i] = min + (max - min) * ((double) rand() / RAND_MAX);
    }

}


// ARITHMETIC (all return NEW matrices — caller must free) 


// VISUAL: index = row * m->cols + col;
// index = (elements in previous rows) + (position in current row);

/*
 * matrix_add
 * Element-wise addition: result[i][j] = a[i][j] + b[i][j]
 *
 * Returns: New Matrix, or NULL if either input is NULL,
 *          shapes don't match, or allocation fails.
 * Ownership: Caller must free the result.
 */
Matrix *matrix_add(const Matrix *a, const Matrix *b) {
    // Input null check
    if (!a || !b) {
        return NULL;
    }

    // Shape check
    if (a->rows != b->rows || a->cols != b->cols) {
        return NULL;
    }

    // Allocation fail check
    Matrix* result = matrix_create(a->rows, a->cols);
    if (!result) {
        return NULL;
    }

    // Loop: element wise addition
    size_t size = a->cols * a->rows;
    for (size_t i = 0; i < size; i++) {
        result->data[i] = a->data[i] + b->data[i];
    }

    return result;
}

/*
 * matrix_subtract
 * Element-wise subtraction: result[i][j] = a[i][j] - b[i][j]
 *
 * Returns: New Matrix, or NULL on error (same conditions as matrix_add).
 * Ownership: Caller must free the result.
 */
Matrix *matrix_subtract(const Matrix *a, const Matrix *b) {
    // Input null check
    if (!a || !b) {
        return NULL;
    }

    // Shape check
    if (a->rows != b->rows || a->cols != b->cols) {
        return NULL;
    }

    // Allocation fail check
    Matrix* result = matrix_create(a->rows, a->cols);
    if (!result) {
        return NULL;
    }

    // Loop: element wise subtraction
    size_t size = a->cols * a->rows;
    for (size_t i = 0; i < size; i++) {
        result->data[i] = a->data[i] - b->data[i];
    }

    return result;
}

/*
 * matrix_scale
 * Multiplies every element by a scalar: result[i][j] = m[i][j] * scalar
 *
 * Returns: New Matrix, or NULL if m is NULL or allocation fails.
 * Ownership: Caller must free the result.
 */
Matrix *matrix_scale(const Matrix *m, double scalar) {
    // Input null check
    if (!m) {
        return NULL;
    }

    // Allocation fail check
    Matrix* result = matrix_create(m->rows, m->cols);
    if (!result) {
        return NULL;
    }

    // Loop: element wise scalar multiplication
    size_t size = m->cols * m->rows;
    for (size_t i = 0; i < size; i++) {
        result->data[i] = m->data[i] * scalar;
    }

    return result;
}

/*
 * matrix_hadamard
 * Element-wise (Hadamard) product: result[i][j] = a[i][j] * b[i][j]
 *
 * Returns: New Matrix, or NULL if inputs are NULL, shapes don't match,
 *          or allocation fails.
 * Ownership: Caller must free the result.
 */
Matrix *matrix_hadamard(const Matrix *a, const Matrix *b) {
    // Input null check
    if (!a || !b) {
        return NULL;
    }

    // Shape check
    if (a->rows != b->rows || a->cols != b->cols) {
        return NULL;
    }

    // Allocation fail check
    Matrix* result = matrix_create(a->rows, a->cols);
    if (!result) {
        return NULL;
    }

    // Loop: element wise hadamard
    size_t size = a->cols * a->rows;
    for (size_t i = 0; i < size; i++) {
        result->data[i] = a->data[i] * b->data[i];
    }

    return result;
}

/*
 * matrix_multiply
 * Standard matrix multiplication.
 * Inner dimensions must match (a->cols == b->rows).
 * Result shape is (a->rows × b->cols).
 *
 * Returns: New Matrix, or NULL if inputs are NULL, dimensions are
 *          incompatible, or allocation fails.
 * Ownership: Caller must free the result.
 */
Matrix *matrix_multiply(const Matrix *a, const Matrix *b) {
    if (!a || !b || a->cols != b->rows) {
        return NULL;
    }

    Matrix* result = matrix_create(a->rows, b->cols);
    if (!result) {
        return NULL;
    }  // Allocation error

    size_t row_size;
    size_t col_size;
    size_t sum;
    for (size_t i = 0; i < row_size; i++) {
        for (size_t j = 0; j < col_size; j++) {
            sum = 0;
            // For each shared dimension k:
            // TODO

        }


    }


    return result;
}

/*
 * matrix_transpose
 * Returns the transpose of the matrix (rows and columns swapped).
 *
 * Returns: New Matrix of shape (m->cols × m->rows), or NULL on error.
 * Ownership: Caller must free the result.
 */
Matrix *matrix_transpose(const Matrix *m) {
    /* TODO */
    return NULL;
}




// I/O


/*
 * matrix_print
 * Prints the matrix to stdout in a human-readable format.
 * Prints "(null matrix)" if m is NULL.
 */
void matrix_print(const Matrix *m) {
    if (!m) {
        printf("(null matrix)\n");
        return;
    }
    for (size_t i = 0; i < m->rows; i++) {
        for (size_t j = 0; j < m->cols; j++) {
            printf("%8.4f ", matrix_get(m, i, j));
        }
        printf("\n");
    }
}

/*
 * matrix_save
 * Saves the matrix to a binary file.
 * Format: [uint64_t rows][uint64_t cols][double data...]
 *
 * Returns: 0 on success, non-zero on failure
 *          (NULL matrix, can't open file, write error, etc.).
 */
int matrix_save(const Matrix *m, const char *path) {
    if (!m) {
        return EXIT_FAILURE;
    }


    
    return EXIT_SUCCESS;
}

/*
 * matrix_load
 * Loads a matrix from a binary file created by matrix_save.
 *
 * Returns: New Matrix, or NULL if the file can't be opened,
 *          is malformed, or allocation fails.
 * Ownership: Caller must free the returned Matrix.
 */
Matrix *matrix_load(const char *path) {
    /* TODO */
    return NULL;
}






// HELPERS


/*
 * matrix_sum
 * Returns the sum of all elements in the matrix.
 * Returns 0.0 if m is NULL.
 */
double matrix_sum(const Matrix *m) {
    if (!m)
        return 0.0;
    double s = 0.0;
    size_t n = m->rows * m->cols;
    for (size_t i = 0; i < n; i++)
        s += m->data[i];
    return s;
}
