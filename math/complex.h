
#ifndef COMPLEX_H
#define COMPLEX_H

typedef struct {
    double real;
    double imag;
} Complex;

/*
  Creates a complex number.
  :param real Real component.
  :param imag Imaginary component.
  :return A complex number.
 */
Complex complex_create(double real, double imag);

//adds 2 complex numbers, return a + b
Complex complex_add(Complex a, Complex b);

//substracts 2 complex numbers, return a - b
Complex complex_subtract(Complex a, Complex b);

//multiplies 2 complex numbers, return a * b
Complex complex_multiply(Complex a, Complex b);

//Divides two complex numbers.
//:param result: Pointer to the output.
//:return: 1 on success, 0 on failure.
Complex complex_divide(Complex a, Complex b);

//Returns the complex conjugate.
Complex complex_conjugate(Complex a);


//Returns the modulus.
double complex_modulus(Complex a);

//Returns the squared modulus.
double complex_modulus_squared(Complex a);

//Returns the phase in radians.
double complex_phase(Complex a);


//Creates a complex number from amplitude and phase.
Complex complex_from_polar(double amplitude, double phase);

#endif
