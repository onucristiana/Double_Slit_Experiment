
#include "raylib.h"

#include "graphics/renderer.h"
#include "services/simulation.h"
#include "ui/controls.h"

#include <stdio.h>

int main(void) {
    Controls controls;
    controls_init(&controls);

    Simulation *simulation = simulation_create(
        800,
        600,
        0.02,
        0.015,
        controls.wavelength_nm * 1e-9,
        controls.slit_distance_mm * 1e-3,
        controls.screen_distance_m,
        1.0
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
        float delta_time = GetFrameTime();

        int changed = controls_update(
            &controls, delta_time
        );

        if (changed) {
            int success = simulation_set_parameters(
                simulation,
                controls.wavelength_nm * 1e-9,
                controls.slit_distance_mm * 1e-3,
                controls.screen_distance_m,
                1.0
            );

            if (success) {
                simulation_calculate(simulation);
            }
        }

        renderer_draw(simulation, &controls);
    }

    renderer_close();
    simulation_destroy(simulation);

    return 0;
}
