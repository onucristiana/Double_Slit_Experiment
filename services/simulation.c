
#include "simulation.h"
#include "../math/wave.h"

#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#ifndef SIMULATION_MALLOC
#define SIMULATION_MALLOC malloc
#endif

#ifndef SIMULATION_CALLOC
#define SIMULATION_CALLOC calloc
#endif

static int valid_parameters(
    double wavelength, double slit_distance,
    double screen_distance, double amplitude
) {
    return isfinite(wavelength) && wavelength > 0.0 &&
           isfinite(slit_distance) && slit_distance > 0.0 &&
           isfinite(screen_distance) && screen_distance > 0.0 &&
           isfinite(amplitude) && amplitude >= 0.0;
}

#ifdef SIMULATION_TEST_ALLOCATORS
void *test_malloc(size_t size);
void *test_calloc(size_t count, size_t size);
#endif

int simulation_valid_dimensions(size_t width, size_t height) {
    if (width == 0 || height == 0) {
        return 0;
    }

    if (width > SIZE_MAX / height) {
        return 0;
    }

    size_t count = width * height;

    if (count > SIZE_MAX / sizeof(double)) {
        return 0;
    }

    return 1;
}

Simulation *simulation_create(
    int width, int height,
    double screen_width, double screen_height,
    double wavelength, double slit_distance,
    double screen_distance, double amplitude
) {
    if (width <= 0 || height <= 0 ||
        !isfinite(screen_width) || screen_width <= 0.0 ||
        !isfinite(screen_height) || screen_height <= 0.0 ||
        !valid_parameters(wavelength, slit_distance,
                          screen_distance, amplitude)) {
        return NULL;
    }

    size_t w = (size_t)width;
    size_t h = (size_t)height;

    if (!simulation_valid_dimensions(w, h)) {
        return NULL;
    }

    size_t count = w * h;

    Simulation *simulation = SIMULATION_MALLOC(sizeof(Simulation));

    if (simulation == NULL) {
        return NULL;
    }

    simulation->intensity = SIMULATION_CALLOC(count, sizeof(double));

    if (simulation->intensity == NULL) {
        free(simulation);
        return NULL;
    }

    simulation->width = width;
    simulation->height = height;
    simulation->screen_width = screen_width;
    simulation->screen_height = screen_height;

    simulation->wavelength = wavelength;
    simulation->slit_distance = slit_distance;
    simulation->screen_distance = screen_distance;
    simulation->amplitude = amplitude;

    return simulation;
}

void simulation_destroy(Simulation *simulation) {
    if (simulation == NULL) {
        return;
    }

    free(simulation->intensity);
    free(simulation);
}

int simulation_set_parameters(
    Simulation *simulation,
    double wavelength, double slit_distance,
    double screen_distance, double amplitude
) {
    if (simulation == NULL ||
        !valid_parameters(wavelength, slit_distance,
                          screen_distance, amplitude)) {
        return 0;
    }

    simulation->wavelength = wavelength;
    simulation->slit_distance = slit_distance;
    simulation->screen_distance = screen_distance;
    simulation->amplitude = amplitude;

    return 1;
}

int simulation_calculate(Simulation *simulation) {
    if (simulation == NULL || simulation->intensity == NULL) {
        return 0;
    }

    if (!valid_parameters(
            simulation->wavelength,
            simulation->slit_distance,
            simulation->screen_distance,
            simulation->amplitude)) {
        return 0;
    }

    if (simulation->width <= 0 || simulation->height <= 0 ||
        !isfinite(simulation->screen_width) ||
        simulation->screen_width <= 0.0 ||
        !isfinite(simulation->screen_height) ||
        simulation->screen_height <= 0.0) {
        return 0;
    }

    /*
     * The two slits are represented as point sources
     * in a 2D cross-section of the experiment.
     */
    Vector2 slit1 = vector2_create(
        0.0, simulation->slit_distance / 2.0
    );

    Vector2 slit2 = vector2_create(
        0.0, -simulation->slit_distance / 2.0
    );

    for (int y = 0; y < simulation->height; y++) {

        /*
         * Convert the horizontal pixel position
         * on the detector into a physical coordinate.
         *
         * We use y as the transverse coordinate
         * in the physical 2D cross-section.
         */
        double position = (
            ((double)y + 0.5) / simulation->height - 0.5
        ) * simulation->screen_height;

        Vector2 point = vector2_create(
            simulation->screen_distance, position
        );

        double intensity = double_slit_intensity(
            slit1,
            slit2,
            point,
            simulation->wavelength,
            simulation->amplitude
        );

        if (!isfinite(intensity)) {
            return 0;
        }

        /*
         * The idealized slit model is uniform
         * along the other screen direction.
         */
        for (int x = 0; x < simulation->width; x++) {
            size_t index =
                (size_t)y * simulation->width + x;

            simulation->intensity[index] = intensity;
        }
    }

    return 1;
}

double simulation_get_intensity(
    const Simulation *simulation, int x, int y
) {
    if (simulation == NULL || simulation->intensity == NULL) {
        return NAN;
    }

    if (x < 0 || x >= simulation->width ||
        y < 0 || y >= simulation->height) {
        return NAN;
    }

    size_t index = (size_t)y * simulation->width + x;

    return simulation->intensity[index];
}

int simulation_normalize(Simulation *simulation) {
    if (simulation == NULL || simulation->intensity == NULL ||
        simulation->width <= 0 || simulation->height <= 0) {
        return 0;
    }

    size_t count =
        (size_t)simulation->width * simulation->height;

    double maximum = 0.0;

    for (size_t i = 0; i < count; i++) {
        double value = simulation->intensity[i];

        if (!isfinite(value) || value < 0.0) {
            return 0;
        }

        if (value > maximum) {
            maximum = value;
        }
    }

    if (maximum == 0.0) {
        return 1;
    }

    for (size_t i = 0; i < count; i++) {
        simulation->intensity[i] /= maximum;
    }

    return 1;
}
