#include "matrix.h"
#include <assert.h>
#include <math.h>

#define EPSILON 1e-9

void test_create_and_set(void) {
    Matrix *m = matrix_create(2, 2);
    assert(m != NULL);
    matrix_set(m, 0, 0, 3.14);
    assert(fabs(matrix_get(m, 0, 0) - 3.14) < EPSILON);
    matrix_free(m);
}

int main(void) {
    test_create_and_set();
    /* add more tests */
    printf("All tests passed!\n");
    return 0;
}