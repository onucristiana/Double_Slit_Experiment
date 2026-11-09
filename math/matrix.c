
#include "matrix.h"
#include <math.h>

Matrix2 matrix2_create(double a, double b,
                       double c, double d) {
    Matrix2 result = {{{a, b}, {c, d}}};
    return result;
}

Matrix2 matrix2_add(Matrix2 a, Matrix2 b) {
    Matrix2 result;

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            result.values[i][j] =
                a.values[i][j] + b.values[i][j];
        }
    }
    return result;
}

Matrix2 matrix2_subtract(Matrix2 a, Matrix2 b) {
    Matrix2 result;

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            result.values[i][j] =
                a.values[i][j] - b.values[i][j];
        }
    }
    return result;
}

Matrix2 matrix2_scale(Matrix2 a, double scalar) {
    Matrix2 result;

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            result.values[i][j] =
                a.values[i][j] * scalar;
        }
    }
    return result;
}

Matrix2 matrix2_multiply(Matrix2 a, Matrix2 b) {
    Matrix2 result = matrix2_create(0, 0, 0, 0);

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            for (int k = 0; k < 2; k++) {
                result.values[i][j] +=
                    a.values[i][k] * b.values[k][j];
            }
        }
    }
    return result;
}

Vector2 matrix2_multiply_vector(Matrix2 a, Vector2 v) {
    return vector2_create(
        a.values[0][0] * v.x + a.values[0][1] * v.y,
        a.values[1][0] * v.x + a.values[1][1] * v.y
    );
}

Matrix2 matrix2_transpose(Matrix2 a) {
    return matrix2_create(
        a.values[0][0], a.values[1][0],
        a.values[0][1], a.values[1][1]
    );
}

double matrix2_determinant(Matrix2 a) {
    return a.values[0][0] * a.values[1][1]
         - a.values[0][1] * a.values[1][0];
}

Matrix2 matrix2_inverse(Matrix2 a) {
    double det = matrix2_determinant(a);

    if (det == 0.0) {
        return matrix2_create(NAN, NAN, NAN, NAN);
    }

    return matrix2_create(
         a.values[1][1] / det,
        -a.values[0][1] / det,
        -a.values[1][0] / det,
         a.values[0][0] / det
    );
}

Matrix2 matrix2_identity(void) {
    return matrix2_create(1, 0, 0, 1);
}
