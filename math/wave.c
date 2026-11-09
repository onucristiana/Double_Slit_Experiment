
#include "wave.h"
#include <math.h>

#define PI 3.14159265358979323846

double wave_number(double wavelength) {
    if (!isfinite(wavelength) || wavelength <= 0.0) {
        return NAN;
    }

    return 2.0 * PI / wavelength;
}

double wave_phase(double wavelength, double distance,
                  double initial_phase) {
    if (!isfinite(distance) || !isfinite(initial_phase)) {
        return NAN;
    }

    return wave_number(wavelength) * distance + initial_phase;
}

Complex wave_amplitude(double amplitude, double wavelength,
                       double distance, double initial_phase) {
    if (!isfinite(amplitude) || amplitude < 0.0) {
        return complex_create(NAN, NAN);
    }

    double phase = wave_phase(
        wavelength, distance, initial_phase
    );

    if (!isfinite(phase)) {
        return complex_create(NAN, NAN);
    }

    return complex_from_polar(amplitude, phase);
}

Complex wave_superposition(Complex a, Complex b) {
    return complex_add(a, b);
}

double wave_intensity(Complex wave) {
    return complex_modulus_squared(wave);
}

double double_slit_intensity(Vector2 slit1, Vector2 slit2,
                            Vector2 point, double wavelength,
                            double amplitude) {
    if (!isfinite(slit1.x) || !isfinite(slit1.y) ||
        !isfinite(slit2.x) || !isfinite(slit2.y) ||
        !isfinite(point.x) || !isfinite(point.y)) {
        return NAN;
    }

    double distance1 = vector2_distance(slit1, point);
    double distance2 = vector2_distance(slit2, point);

    Complex wave1 = wave_amplitude(
        amplitude, wavelength, distance1, 0.0
    );

    Complex wave2 = wave_amplitude(
        amplitude, wavelength, distance2, 0.0
    );

    Complex total = wave_superposition(wave1, wave2);

    return wave_intensity(total);
}
