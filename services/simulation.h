
#ifndef SIMULATION_H
#include <stddef.h>
#define SIMULATION_H

typedef struct {
    double wavelength;
    double slit_distance;
    double screen_distance;
    double amplitude;

    int width;
    int height;

    double screen_width;
    double screen_height;

    double *intensity;
} Simulation;


//Creates a simulation and allocates memory for the intensity grid.
//Returns NULL if the parameters or allocation are invalid.
Simulation *simulation_create(
    int width, int height,
    double screen_width, double screen_height,
    double wavelength, double slit_distance,
    double screen_distance, double amplitude
);


//Frees all memory allocated for the simulation.
void simulation_destroy(Simulation *simulation);


//Updates the physical parameters.
//Returns 1 on success, 0 for invalid input.
int simulation_set_parameters(
    Simulation *simulation,
    double wavelength, double slit_distance,
    double screen_distance, double amplitude
);


//Calculates the intensity of every pixel.
//Returns 1 on success, 0 on failure.
int simulation_calculate(Simulation *simulation);


//Returns the raw intensity at a pixel.
//Returns NAN for an invalid pixel or simulation.
double simulation_get_intensity(
    const Simulation *simulation, int x, int y
);


//Normalizes intensities to the interval [0, 1].
//Returns 1 on success, 0 on failure.
int simulation_normalize(Simulation *simulation);

int simulation_valid_dimensions(size_t width, size_t height);

#endif
