
#include "../math/matrix.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

#define EPSILON 1e-9

static int almost_equal(double a, double b) {
    return fabs(a - b) < EPSILON;
}

static void assert_matrix_equal(Matrix2 a, Matrix2 b) {
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            assert(almost_equal(
                a.values[i][j], b.values[i][j]
            ));
        }
    }
}

void test_matrix2_create(void) {
    Matrix2 a = matrix2_create(1, 2, 3, 4);

    assert(almost_equal(a.values[0][0], 1));
    assert(almost_equal(a.values[0][1], 2));
    assert(almost_equal(a.values[1][0], 3));
    assert(almost_equal(a.values[1][1], 4));
}

void test_matrix2_add(void) {
    Matrix2 a = matrix2_create(1, 2, 3, 4);
    Matrix2 b = matrix2_create(5, 6, 7, 8);

    Matrix2 result = matrix2_add(a, b);

    assert_matrix_equal(
        result,
        matrix2_create(6, 8, 10, 12)
    );
}

void test_matrix2_subtract(void) {
    Matrix2 a = matrix2_create(1, 2, 3, 4);
    Matrix2 b = matrix2_create(5, 6, 7, 8);

    Matrix2 result = matrix2_subtract(a, b);

    assert_matrix_equal(
        result,
        matrix2_create(-4, -4, -4, -4)
    );
}

void test_matrix2_scale(void) {
    Matrix2 a = matrix2_create(1, 2, 3, 4);

    Matrix2 result = matrix2_scale(a, 2);

    assert_matrix_equal(
        result,
        matrix2_create(2, 4, 6, 8)
    );

    result = matrix2_scale(a, 0);

    assert_matrix_equal(
        result,
        matrix2_create(0, 0, 0, 0)
    );

    result = matrix2_scale(a, -1);

    assert_matrix_equal(
        result,
        matrix2_create(-1, -2, -3, -4)
    );
}

void test_matrix2_multiply(void) {
    Matrix2 a = matrix2_create(1, 2, 3, 4);
    Matrix2 b = matrix2_create(5, 6, 7, 8);

    Matrix2 result = matrix2_multiply(a, b);

    assert_matrix_equal(
        result,
        matrix2_create(19, 22, 43, 50)
    );

    result = matrix2_multiply(a, matrix2_identity());

    assert_matrix_equal(result, a);
}

void test_matrix2_multiply_vector(void) {
    Matrix2 a = matrix2_create(1, 2, 3, 4);
    Vector2 v = vector2_create(2, 3);

    Vector2 result = matrix2_multiply_vector(a, v);

    assert(almost_equal(result.x, 8));
    assert(almost_equal(result.y, 18));
}

void test_matrix2_transpose(void) {
    Matrix2 a = matrix2_create(1, 2, 3, 4);

    Matrix2 result = matrix2_transpose(a);

    assert_matrix_equal(
        result,
        matrix2_create(1, 3, 2, 4)
    );
}

void test_matrix2_determinant(void) {
    Matrix2 a = matrix2_create(1, 2, 3, 4);

    assert(almost_equal(matrix2_determinant(a), -2));

    Matrix2 b = matrix2_create(1, 2, 2, 4);

    assert(almost_equal(matrix2_determinant(b), 0));
}

void test_matrix2_inverse(void) {
    Matrix2 a = matrix2_create(1, 2, 3, 4);

    Matrix2 result = matrix2_inverse(a);

    assert_matrix_equal(
        result,
        matrix2_create(-2, 1, 1.5, -0.5)
    );

    assert_matrix_equal(
        matrix2_multiply(a, result),
        matrix2_identity()
    );
}

void test_matrix2_inverse_invalid(void) {
    Matrix2 a = matrix2_create(1, 2, 2, 4);

    Matrix2 result = matrix2_inverse(a);

    assert(isnan(result.values[0][0]));
    assert(isnan(result.values[0][1]));
    assert(isnan(result.values[1][0]));
    assert(isnan(result.values[1][1]));
}

void test_matrix2_identity(void) {
    Matrix2 result = matrix2_identity();

    assert_matrix_equal(
        result,
        matrix2_create(1, 0, 0, 1)
    );
}

void run_matrix_tests(void) {
    test_matrix2_create();
    test_matrix2_add();
    test_matrix2_subtract();
    test_matrix2_scale();
    test_matrix2_multiply();
    test_matrix2_multiply_vector();
    test_matrix2_transpose();
    test_matrix2_determinant();
    test_matrix2_inverse();
    test_matrix2_inverse_invalid();
    test_matrix2_identity();

    printf("All matrix tests passed!\n");
}
