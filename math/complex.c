
#include "complex.h"
#include <math.h>
#include <stddef.h>

Complex complex_create(double real, double imag) {
    Complex result;
    result.real = real;
    result.imag = imag;
    return result;
}

Complex complex_add(Complex a, Complex b) {
    return complex_create(
        a.real + b.real,
        a.imag + b.imag
    );
}

Complex complex_subtract(Complex a, Complex b) {
    return complex_create(
        a.real - b.real,
        a.imag - b.imag
    );
}

//(a + bi)*(c + di) = ac + adi + bci - bd
Complex complex_multiply(Complex a, Complex b) {
    return complex_create(
        a.real * b.real - a.imag * b.imag,
        a.real * b.imag + a.imag * b.real
    );
}

Complex complex_divide(Complex a, Complex b) {
    double denominator = b.real * b.real + b.imag * b.imag;

    if (denominator == 0) {
        return complex_create(NAN, NAN);
    }

    return complex_create(
        (a.real * b.real + a.imag * b.imag) / denominator,
        (a.imag * b.real - a.real * b.imag) / denominator
    );
}

Complex complex_conjugate(Complex a) {
    return complex_create(a.real, -a.imag);
}

double complex_modulus(Complex a) {
    return hypot(a.real, a.imag);
}

double complex_modulus_squared(Complex a) {
    return a.real * a.real + a.imag * a.imag;
}

double complex_phase(Complex a) {
    return atan2(a.imag, a.real);
}

Complex complex_from_polar(double amplitude, double phase) {
    return complex_create(
        amplitude * cos(phase),
        amplitude * sin(phase)
    );
}
