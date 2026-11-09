
#include "graphics/renderer.h"
#include "services/simulation.h"

#include <stdio.h>

int main(void) {
    Simulation *simulation = simulation_create(
        800,       // Width in pixels
        600,       // Height in pixels
        0.02,      // Physical screen width: 20 mm
        0.015,     // Physical screen height: 15 mm
        500e-9,    // Wavelength: 500 nm
        0.0002,    // Slit separation: 0.2 mm
        1.0,       // Distance to screen: 1 m
        1.0        // Amplitude
    );

    if (simulation == NULL) {
        printf("Failed to create simulation.\n");
        return 1;
    }

    if (!simulation_calculate(simulation)) {
        printf("Failed to calculate simulation.\n");
        simulation_destroy(simulation);
        return 1;
    }

    renderer_init(1200, 800);

    while (!renderer_should_close()) {
        renderer_draw(simulation);
    }

    renderer_close();
    simulation_destroy(simulation);

    return 0;
}
