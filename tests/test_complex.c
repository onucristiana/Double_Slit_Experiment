
#include "../math/complex.h"
#include <assert.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>

#define EPSILON 1e-9

static int almost_equal(double a, double b) {
    return isfinite(a) && isfinite(b) &&
           fabs(a - b) <= EPSILON;
}

void test_complex_create(void) {
    Complex z = complex_create(3, 4);

    assert(almost_equal(z.real, 3));
    assert(almost_equal(z.imag, 4));
}

void test_complex_add(void) {
    Complex a = complex_create(3, 4);
    Complex b = complex_create(1, 2);
    Complex result = complex_add(a, b);

    assert(almost_equal(result.real, 4));
    assert(almost_equal(result.imag, 6));
}

void test_complex_subtract(void) {
    Complex a = complex_create(3, 4);
    Complex b = complex_create(1, 2);
    Complex result = complex_subtract(a, b);

    assert(almost_equal(result.real, 2));
    assert(almost_equal(result.imag, 2));
}

void test_complex_multiply(void) {
    Complex a = complex_create(3, 4);
    Complex b = complex_create(1, 2);
    Complex result = complex_multiply(a, b);

    assert(almost_equal(result.real, -5));
    assert(almost_equal(result.imag, 10));
}


void test_complex_divide(void) {
    Complex a = complex_create(3, 4);
    Complex b = complex_create(1, 2);

    Complex result = complex_divide(a, b);

    assert(almost_equal(result.real, 2.2));
    assert(almost_equal(result.imag, -0.4));

    a = complex_create(-3, -4);
    result = complex_divide(a, b);

    assert(almost_equal(result.real, -2.2));
    assert(almost_equal(result.imag, 0.4));

    a = complex_create(0, 0);
    result = complex_divide(a, b);

    assert(almost_equal(result.real, 0));
    assert(almost_equal(result.imag, 0));

    a = complex_create(3, 4);
    result = complex_divide(a, a);

    assert(almost_equal(result.real, 1));
    assert(almost_equal(result.imag, 0));
}

void test_complex_divide_invalid(void) {
    Complex a = complex_create(3, 4);
    Complex b = complex_create(0, 0);

    Complex result = complex_divide(a, b);

    assert(isnan(result.real));
    assert(isnan(result.imag));

    a = complex_create(0, 0);
    result = complex_divide(a, b);

    assert(isnan(result.real));
    assert(isnan(result.imag));
}

void test_complex_conjugate(void) {
    Complex a = complex_create(3, 4);
    Complex result = complex_conjugate(a);

    assert(almost_equal(result.real, 3));
    assert(almost_equal(result.imag, -4));
}

void test_complex_modulus(void) {
    Complex a = complex_create(3, 4);

    assert(almost_equal(complex_modulus(a), 5));
    assert(almost_equal(complex_modulus_squared(a), 25));
}

void test_complex_phase(void) {
    Complex a = complex_create(0, 1);
    double pi = acos(-1.0);

    assert(almost_equal(complex_phase(a), pi / 2));
}

void test_complex_from_polar(void) {
    double pi = acos(-1.0);

    Complex a = complex_from_polar(2, pi / 2);

    assert(almost_equal(a.real, 0));
    assert(almost_equal(a.imag, 2));
}

void test_complex_interference(void) {
    double pi = acos(-1.0);

    Complex a = complex_from_polar(1, 0);
    Complex b = complex_from_polar(1, pi);

    Complex total = complex_add(a, b);

    // Opposite phases produce destructive interference.
    assert(almost_equal(complex_modulus_squared(total), 0));

    b = complex_from_polar(1, 0);
    total = complex_add(a, b);

    // Equal phases produce constructive interference.
    assert(almost_equal(complex_modulus_squared(total), 4));
}

void run_complex_tests(void) {
    test_complex_create();
    test_complex_add();
    test_complex_subtract();
    test_complex_multiply();
    test_complex_divide();
    test_complex_divide_invalid();
    test_complex_conjugate();
    test_complex_modulus();
    test_complex_phase();
    test_complex_from_polar();
    test_complex_interference();

    printf("All complex tests passed!\n");
}
