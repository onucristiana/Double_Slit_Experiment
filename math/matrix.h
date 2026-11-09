
#ifndef MATRIX_H
#define MATRIX_H

#include "vector.h"

typedef struct {
    double values[2][2];
} Matrix2;

Matrix2 matrix2_create(double a, double b,
                       double c, double d);

Matrix2 matrix2_add(Matrix2 a, Matrix2 b);
Matrix2 matrix2_subtract(Matrix2 a, Matrix2 b);
Matrix2 matrix2_scale(Matrix2 a, double scalar);
Matrix2 matrix2_multiply(Matrix2 a, Matrix2 b);

Vector2 matrix2_multiply_vector(Matrix2 a, Vector2 v);

Matrix2 matrix2_transpose(Matrix2 a);
double matrix2_determinant(Matrix2 a);

Matrix2 matrix2_inverse(Matrix2 a);

Matrix2 matrix2_identity(void);

#endif
