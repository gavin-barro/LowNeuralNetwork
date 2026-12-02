
#include "matrix.h"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>

#define EPSILON 1e-9

// HELPER FUNCTIONS

static void assert_equal(double actual, double expected) {
    assert(fabs(actual - expected) < EPSILON);
}


// LIFECYCLE TESTS

void test_create_and_set(void) {
    Matrix *m = matrix_create(2, 3);

    assert(m != NULL);
    assert(m->rows == 2);
    assert(m->cols == 3);
    assert(m->data != NULL);

    // Check zero initialization
    for (size_t i = 0; i < 6; i++) {
        assert_equal(m->data[i], 0.0);
    }

    // Check setting and getting elements
    matrix_set(m, 0, 0, 3.14);
    matrix_set(m, 1, 2, 7.5);

    assert_equal(matrix_get(m, 0, 0), 3.14);
    assert_equal(matrix_get(m, 1, 2), 7.5);

    // Check row-major storage
    assert_equal(m->data[5], 7.5);

    matrix_free(m);

    printf("[PASS] test_create_and_set\n");
}

void test_invalid_inputs(void) {
    // Invalid dimensions
    assert(matrix_create(0, 3) == NULL);
    assert(matrix_create(3, 0) == NULL);
    assert(matrix_create(0, 0) == NULL);

    // Integer overflow protection
    assert(matrix_create(SIZE_MAX, 2) == NULL);
    assert(matrix_create(SIZE_MAX, 1) == NULL);

    // Freeing NULL should be safe
    matrix_free(NULL);

    Matrix *m = matrix_create(2, 3);
    assert(m != NULL);

    // Invalid reads
    assert_equal(matrix_get(m, 2, 0), 0.0);
    assert_equal(matrix_get(m, 0, 3), 0.0);
    assert_equal(matrix_get(NULL, 0, 0), 0.0);

    // Invalid writes
    matrix_set(m, 2, 0, 100.0);
    matrix_set(m, 0, 3, 100.0);
    matrix_set(NULL, 0, 0, 100.0);

    // Verify matrix remains unchanged
    for (size_t i = 0; i < 6; i++) {
        assert_equal(m->data[i], 0.0);
    }

    matrix_free(m);

    printf("[PASS] test_invalid_inputs\n");
}

void test_copy(void) {
    Matrix *original = matrix_create(2, 3);
    assert(original != NULL);

    for (size_t i = 0; i < 6; i++) {
        original->data[i] = (double)(i + 1);
    }

    Matrix *copy = matrix_copy(original);

    assert(copy != NULL);
    assert(copy != original);
    assert(copy->data != original->data);

    // Check dimensions
    assert(copy->rows == original->rows);
    assert(copy->cols == original->cols);

    // Check contents
    for (size_t i = 0; i < 6; i++) {
        assert_equal(copy->data[i], original->data[i]);
    }

    // Verify deep copy
    matrix_set(copy, 0, 0, 99.0);

    assert_equal(matrix_get(copy, 0, 0), 99.0);
    assert_equal(matrix_get(original, 0, 0), 1.0);

    // Free original and verify copy still works
    matrix_free(original);
    assert_equal(matrix_get(copy, 1, 2), 6.0);

    matrix_free(copy);

    // NULL input
    assert(matrix_copy(NULL) == NULL);

    printf("[PASS] test_copy\n");
}


// INITIALIZATION TESTS

void test_fill(void) {
    Matrix *m = matrix_create(2, 3);
    assert(m != NULL);

    matrix_fill(m, 5.0);

    for (size_t i = 0; i < 6; i++) {
        assert_equal(m->data[i], 5.0);
    }

    // Fill with negative values
    matrix_fill(m, -2.5);

    for (size_t i = 0; i < 6; i++) {
        assert_equal(m->data[i], -2.5);
    }

    // Fill with zero
    matrix_fill(m, 0.0);

    for (size_t i = 0; i < 6; i++) {
        assert_equal(m->data[i], 0.0);
    }

    matrix_fill(NULL, 5.0);

    matrix_free(m);

    printf("[PASS] test_fill\n");
}

void test_random(void) {
    Matrix *m = matrix_create(10, 10);
    assert(m != NULL);

    // Fixed seed for reproducible tests
    srand(42);

    // Test positive and negative bounds
    matrix_random(m, -5.0, 5.0);

    for (size_t i = 0; i < 100; i++) {
        assert(m->data[i] >= -5.0);
        assert(m->data[i] <= 5.0);
    }

    // Test entirely negative range
    matrix_random(m, -10.0, -2.0);

    for (size_t i = 0; i < 100; i++) {
        assert(m->data[i] >= -10.0);
        assert(m->data[i] <= -2.0);
    }

    // Equal bounds
    matrix_random(m, 3.0, 3.0);

    for (size_t i = 0; i < 100; i++) {
        assert_equal(m->data[i], 3.0);
    }

    // Invalid bounds should leave matrix unchanged
    matrix_random(m, 10.0, 2.0);

    for (size_t i = 0; i < 100; i++) {
        assert_equal(m->data[i], 3.0);
    }

    matrix_random(NULL, 0.0, 1.0);

    matrix_free(m);

    printf("[PASS] test_random\n");
}


// ARITHMETIC TESTS

void test_add(void) {
    Matrix *a = matrix_create(2, 3);
    Matrix *b = matrix_create(2, 3);

    assert(a != NULL);
    assert(b != NULL);

    for (size_t i = 0; i < 6; i++) {
        a->data[i] = (double)(i + 1);
        b->data[i] = (double)(i + 1) * 10.0;
    }

    Matrix *result = matrix_add(a, b);

    assert(result != NULL);
    assert(result->rows == 2);
    assert(result->cols == 3);
    assert(result->data != a->data);
    assert(result->data != b->data);

    double expected[] = {11, 22, 33, 44, 55, 66};

    for (size_t i = 0; i < 6; i++) {
        assert_equal(result->data[i], expected[i]);

        // Verify inputs remain unchanged
        assert_equal(a->data[i], (double)(i + 1));
        assert_equal(b->data[i], (double)(i + 1) * 10.0);
    }

    // NULL inputs
    assert(matrix_add(NULL, b) == NULL);
    assert(matrix_add(a, NULL) == NULL);

    // Same element count, different shape
    Matrix *wrong_shape = matrix_create(3, 2);
    assert(wrong_shape != NULL);
    assert(matrix_add(a, wrong_shape) == NULL);

    matrix_free(wrong_shape);
    matrix_free(result);
    matrix_free(a);
    matrix_free(b);

    printf("[PASS] test_add\n");
}

void test_subtract(void) {
    Matrix *a = matrix_create(2, 2);
    Matrix *b = matrix_create(2, 2);

    assert(a != NULL);
    assert(b != NULL);

    a->data[0] = 10.0;
    a->data[1] = 20.0;
    a->data[2] = 30.0;
    a->data[3] = 40.0;

    b->data[0] = 1.0;
    b->data[1] = 25.0;
    b->data[2] = 3.0;
    b->data[3] = 40.0;

    Matrix *result = matrix_subtract(a, b);

    assert(result != NULL);
    assert(result->rows == 2);
    assert(result->cols == 2);
    assert(result->data != a->data);
    assert(result->data != b->data);

    double expected[] = {9, -5, 27, 0};

    for (size_t i = 0; i < 4; i++) {
        assert_equal(result->data[i], expected[i]);
    }

    // Subtracting a matrix from itself
    Matrix *zero = matrix_subtract(a, a);
    assert(zero != NULL);

    for (size_t i = 0; i < 4; i++) {
        assert_equal(zero->data[i], 0.0);
    }

    // NULL inputs
    assert(matrix_subtract(NULL, b) == NULL);
    assert(matrix_subtract(a, NULL) == NULL);

    // Mismatched dimensions
    Matrix *wrong_shape = matrix_create(1, 4);
    assert(wrong_shape != NULL);
    assert(matrix_subtract(a, wrong_shape) == NULL);

    matrix_free(wrong_shape);
    matrix_free(zero);
    matrix_free(result);
    matrix_free(a);
    matrix_free(b);

    printf("[PASS] test_subtract\n");
}

void test_scale(void) {
    Matrix *m = matrix_create(2, 2);
    assert(m != NULL);

    m->data[0] = 1.0;
    m->data[1] = 2.0;
    m->data[2] = 3.0;
    m->data[3] = 4.0;

    // Positive scalar
    Matrix *result = matrix_scale(m, 3.0);

    assert(result != NULL);
    assert(result->rows == 2);
    assert(result->cols == 2);
    assert(result->data != m->data);

    double expected[] = {3, 6, 9, 12};

    for (size_t i = 0; i < 4; i++) {
        assert_equal(result->data[i], expected[i]);
    }

    // Scale by zero
    Matrix *zero = matrix_scale(m, 0.0);
    assert(zero != NULL);

    // Scale by one
    Matrix *identity = matrix_scale(m, 1.0);
    assert(identity != NULL);

    // Negative scalar
    Matrix *negative = matrix_scale(m, -1.0);
    assert(negative != NULL);

    for (size_t i = 0; i < 4; i++) {
        assert_equal(zero->data[i], 0.0);
        assert_equal(identity->data[i], (double)(i + 1));
        assert_equal(negative->data[i], -(double)(i + 1));

        // Verify original remains unchanged
        assert_equal(m->data[i], (double)(i + 1));
    }

    assert(matrix_scale(NULL, 3.0) == NULL);

    matrix_free(result);
    matrix_free(zero);
    matrix_free(identity);
    matrix_free(negative);
    matrix_free(m);

    printf("[PASS] test_scale\n");
}

void test_hadamard(void) {
    Matrix *a = matrix_create(2, 2);
    Matrix *b = matrix_create(2, 2);

    assert(a != NULL);
    assert(b != NULL);

    for (size_t i = 0; i < 4; i++) {
        a->data[i] = (double)(i + 1);
        b->data[i] = (double)(i + 5);
    }

    Matrix *result = matrix_hadamard(a, b);

    assert(result != NULL);
    assert(result->rows == 2);
    assert(result->cols == 2);
    assert(result->data != a->data);
    assert(result->data != b->data);

    double expected[] = {5, 12, 21, 32};

    for (size_t i = 0; i < 4; i++) {
        assert_equal(result->data[i], expected[i]);
    }

    // Multiplying by an all-ones matrix
    matrix_fill(b, 1.0);

    Matrix *identity = matrix_hadamard(a, b);
    assert(identity != NULL);

    for (size_t i = 0; i < 4; i++) {
        assert_equal(identity->data[i], (double)(i + 1));
        assert_equal(a->data[i], (double)(i + 1));
    }

    // Multiplying by an all-zero matrix
    matrix_fill(b, 0.0);

    Matrix *zero = matrix_hadamard(a, b);
    assert(zero != NULL);

    for (size_t i = 0; i < 4; i++) {
        assert_equal(zero->data[i], 0.0);
    }

    // NULL inputs
    assert(matrix_hadamard(NULL, b) == NULL);
    assert(matrix_hadamard(a, NULL) == NULL);

    // Mismatched dimensions
    Matrix *wrong_shape = matrix_create(1, 4);
    assert(wrong_shape != NULL);
    assert(matrix_hadamard(a, wrong_shape) == NULL);

    matrix_free(wrong_shape);
    matrix_free(result);
    matrix_free(identity);
    matrix_free(zero);
    matrix_free(a);
    matrix_free(b);

    printf("[PASS] test_hadamard\n");
}


// MAIN TEST RUNNER

int main(void) {
    printf("Running matrix tests...\n\n");

    // Lifecycle and element access
    test_create_and_set();
    test_invalid_inputs();
    test_copy();

    // Initialization
    test_fill();
    test_random();

    // Arithmetic
    test_add();
    test_subtract();
    test_scale();
    test_hadamard();

    printf("\nAll tests passed!\n");

    return 0;
}
