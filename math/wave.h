
#ifndef WAVE_H
#define WAVE_H

#include "complex.h"
#include "vector.h"

//Calculates the wave number.
//:param wavelength: The wavelength (must be positive).
//:return: The wave number or NAN for invalid input.
double wave_number(double wavelength);

//Calculates the phase of a wave.
//:param wavelength: The wavelength.
//:param distance: The distance traveled by the wave.
//param initial_phase: The initial phase in radians.
//:return: The phase in radians or NAN for invalid input.
double wave_phase(double wavelength, double distance,
                  double initial_phase);


//Creates the complex amplitude of a wave.
//:param amplitude: The non-negative amplitude.
//:param wavelength: The wavelength.
//:param distance: The distance traveled.
//:param initial_phase: The initial phase in radians.
//:return: The complex wave amplitude.
Complex wave_amplitude(double amplitude, double wavelength,
                       double distance, double initial_phase);


//Adds two complex wave amplitudes.
//:return: The resulting complex amplitude.
Complex wave_superposition(Complex a, Complex b);


//Calculates relative wave intensity.
//:return: The squared modulus of the amplitude.
double wave_intensity(Complex wave);


//Calculates interference intensity at a screen point.
//:param slit1: Position of the first slit.
//:param slit2: Position of the second slit.
//:param point: Position on the screen.
//:param wavelength: The wavelength.
//:param amplitude: The amplitude from each slit.
//:return: The relative intensity or NAN for invalid input.
double double_slit_intensity(Vector2 slit1, Vector2 slit2,
                            Vector2 point, double wavelength,
                            double amplitude);

#endif
