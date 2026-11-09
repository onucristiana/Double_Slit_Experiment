
#ifndef METAL_SIMULATION_H
#define METAL_SIMULATION_H

#include "../services/simulation.h"

/*
 * Initializes Metal resources once.
 * Returns 1 on success, 0 on failure.
 */
int metal_simulation_init(void);

/*
 * Calculates the interference pattern on GPU.
 * Returns 1 on success, 0 on failure.
 */
int metal_simulation_calculate(Simulation *simulation);

/*
 * Releases Metal resources.
 */
void metal_simulation_destroy(void);

#endif
