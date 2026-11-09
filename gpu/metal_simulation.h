
#ifndef METAL_SIMULATION_H
#define METAL_SIMULATION_H

#include "../services/simulation.h"

/*
 * Calculates interference intensities using Metal.
 *
 * Returns 1 on success, 0 on failure.
 * Writes the results into simulation->intensity.
 */
int metal_simulation_calculate(Simulation *simulation);

#endif
