
#include "../services/simulation.h"
#include "../gpu/metal_simulation.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>

void test_metal_simulation(void) {
    Simulation *cpu = simulation_create(
        800, 600,
        0.02, 0.015,
        500e-9, 0.0002,
        1.0, 1.0
    );

    Simulation *gpu = simulation_create(
        800, 600,
        0.02, 0.015,
        500e-9, 0.0002,
        1.0, 1.0
    );

    assert(cpu != NULL);
    assert(gpu != NULL);

    assert(simulation_calculate(cpu) == 1);
    assert(metal_simulation_calculate(gpu) == 1);

    double maximum_error = 0.0;

    for (int y = 0; y < 600; y++) {
        for (int x = 0; x < 800; x++) {
            double cpu_value =
                simulation_get_intensity(cpu, x, y);

            double gpu_value =
                simulation_get_intensity(gpu, x, y);

            double error = fabs(cpu_value - gpu_value);

            if (error > maximum_error) {
                maximum_error = error;
            }
        }
    }

    printf("Maximum CPU/GPU error: %.10f\n",
           maximum_error);

    /*
     * Allow a small difference because the GPU
     * uses float and the CPU uses double.
     */
    assert(maximum_error < 0.01);

    simulation_destroy(cpu);
    simulation_destroy(gpu);

    printf("Metal simulation test passed!\n");
}

int main(void) {
    test_metal_simulation();
    return 0;
}
