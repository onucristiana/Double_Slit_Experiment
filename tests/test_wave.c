
#include "../math/wave.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

#define PI 3.14159265358979323846
#define EPSILON 1e-9

static int almost_equal(double a, double b) {
    return isfinite(a) && isfinite(b) &&
           fabs(a - b) < EPSILON;
}

void test_wave_number(void) {
    assert(almost_equal(wave_number(2.0), PI));
    assert(almost_equal(wave_number(1.0), 2.0 * PI));
}

void test_wave_number_invalid(void) {
    assert(isnan(wave_number(0.0)));
    assert(isnan(wave_number(-1.0)));
    assert(isnan(wave_number(NAN)));
    assert(isnan(wave_number(INFINITY)));
}

void test_wave_phase(void) {
    assert(almost_equal(
        wave_phase(2.0, 1.0, 0.0), PI
    ));

    assert(almost_equal(
        wave_phase(2.0, 2.0, PI / 2.0),
        2.0 * PI + PI / 2.0
    ));
}

void test_wave_phase_invalid(void) {
    assert(isnan(wave_phase(0.0, 1.0, 0.0)));
    assert(isnan(wave_phase(1.0, NAN, 0.0)));
    assert(isnan(wave_phase(1.0, 1.0, NAN)));
}

void test_wave_amplitude(void) {
    Complex result = wave_amplitude(2.0, 4.0, 1.0, 0.0);

    assert(almost_equal(result.real, 0.0));
    assert(almost_equal(result.imag, 2.0));
}

void test_wave_amplitude_invalid(void) {
    Complex result = wave_amplitude(-1.0, 2.0, 1.0, 0.0);

    assert(isnan(result.real));
    assert(isnan(result.imag));

    result = wave_amplitude(1.0, 0.0, 1.0, 0.0);

    assert(isnan(result.real));
    assert(isnan(result.imag));
}

void test_wave_superposition(void) {
    Complex a = complex_create(1.0, 2.0);
    Complex b = complex_create(3.0, -1.0);

    Complex result = wave_superposition(a, b);

    assert(almost_equal(result.real, 4.0));
    assert(almost_equal(result.imag, 1.0));
}

void test_wave_intensity(void) {
    Complex a = complex_create(3.0, 4.0);

    assert(almost_equal(wave_intensity(a), 25.0));

    Complex zero = complex_create(0.0, 0.0);

    assert(almost_equal(wave_intensity(zero), 0.0));
}

void test_double_slit_constructive(void) {
    Vector2 slit1 = vector2_create(0.0, 1.0);
    Vector2 slit2 = vector2_create(0.0, -1.0);
    Vector2 point = vector2_create(10.0, 0.0);

    double intensity = double_slit_intensity(
        slit1, slit2, point, 2.0, 1.0
    );

    assert(almost_equal(intensity, 4.0));
}

void test_double_slit_destructive(void) {
    Vector2 slit1 = vector2_create(0.0, 0.0);
    Vector2 slit2 = vector2_create(0.0, 1.0);
    Vector2 point = vector2_create(10.0, 0.0);

    double distance1 = vector2_distance(slit1, point);
    double distance2 = vector2_distance(slit2, point);

    double wavelength = 2.0 * (distance2 - distance1);

    double intensity = double_slit_intensity(
        slit1, slit2, point, wavelength, 1.0
    );

    assert(almost_equal(intensity, 0.0));
}

void test_double_slit_invalid(void) {
    Vector2 slit1 = vector2_create(0.0, 1.0);
    Vector2 slit2 = vector2_create(0.0, -1.0);
    Vector2 point = vector2_create(10.0, 0.0);

    assert(isnan(double_slit_intensity(
        slit1, slit2, point, 0.0, 1.0
    )));

    assert(isnan(double_slit_intensity(
        slit1, slit2, point, 2.0, -1.0
    )));

    point.x = NAN;

    assert(isnan(double_slit_intensity(
        slit1, slit2, point, 2.0, 1.0
    )));
}


void test_wave_extra_coverage(void) {
    Vector2 s1 = vector2_create(0.0, 0.0001);
    Vector2 s2 = vector2_create(0.0, -0.0001);
    Vector2 p = vector2_create(1.0, 0.0);

    Complex result;

    // Invalid amplitude
    result = wave_amplitude(INFINITY, 500e-9, 1.0, 0.0);
    assert(isnan(result.real));
    assert(isnan(result.imag));

    // Invalid coordinates, one at a time
    Vector2 invalid = s1;
    invalid.x = NAN;
    assert(isnan(double_slit_intensity(invalid, s2, p, 500e-9, 1.0)));

    invalid = s1;
    invalid.y = NAN;
    assert(isnan(double_slit_intensity(invalid, s2, p, 500e-9, 1.0)));

    invalid = s2;
    invalid.x = NAN;
    assert(isnan(double_slit_intensity(s1, invalid, p, 500e-9, 1.0)));

    invalid = s2;
    invalid.y = NAN;
    assert(isnan(double_slit_intensity(s1, invalid, p, 500e-9, 1.0)));

    invalid = p;
    invalid.x = NAN;
    assert(isnan(double_slit_intensity(s1, s2, invalid, 500e-9, 1.0)));

    invalid = p;
    invalid.y = NAN;
    assert(isnan(double_slit_intensity(s1, s2, invalid, 500e-9, 1.0)));

    printf("Extra wave coverage tests passed!\n");
}


void run_wave_tests(void) {
    test_wave_number();
    test_wave_number_invalid();
    test_wave_phase();
    test_wave_phase_invalid();
    test_wave_amplitude();
    test_wave_amplitude_invalid();
    test_wave_superposition();
    test_wave_intensity();
    test_double_slit_constructive();
    test_double_slit_destructive();
    test_double_slit_invalid();
    test_wave_extra_coverage();

    printf("All wave tests passed!\n");
}
