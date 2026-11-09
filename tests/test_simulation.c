
#include "../services/simulation.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdint.h>

#define EPSILON 1e-9

static int almost_equal(double a, double b) {
    return isfinite(a) && isfinite(b) &&
           fabs(a - b) < EPSILON;
}

static Simulation *create_test_simulation(void) {
    return simulation_create(
        100, 80,
        0.02, 0.016,
        500e-9, 0.0002,
        1.0, 1.0
    );
}

void test_simulation_create(void) {
    Simulation *simulation = create_test_simulation();

    assert(simulation != NULL);
    assert(simulation->width == 100);
    assert(simulation->height == 80);
    assert(simulation->intensity != NULL);

    assert(almost_equal(simulation->screen_width, 0.02));
    assert(almost_equal(simulation->screen_height, 0.016));
    assert(almost_equal(simulation->wavelength, 500e-9));

    assert(almost_equal(
        simulation_get_intensity(simulation, 0, 0), 0.0
    ));

    simulation_destroy(simulation);
}

void test_simulation_create_invalid(void) {
    assert(simulation_create(
        0, 80, 0.02, 0.016,
        500e-9, 0.0002, 1.0, 1.0
    ) == NULL);

    assert(simulation_create(
        100, -1, 0.02, 0.016,
        500e-9, 0.0002, 1.0, 1.0
    ) == NULL);

    assert(simulation_create(
        100, 80, -0.02, 0.016,
        500e-9, 0.0002, 1.0, 1.0
    ) == NULL);

    assert(simulation_create(
        100, 80, 0.02, 0.0,
        500e-9, 0.0002, 1.0, 1.0
    ) == NULL);

    assert(simulation_create(
        100, 80, 0.02, 0.016,
        0.0, 0.0002, 1.0, 1.0
    ) == NULL);

    assert(simulation_create(
        100, 80, 0.02, 0.016,
        500e-9, 0.0002, 1.0, -1.0
    ) == NULL);
}

void test_simulation_set_parameters(void) {
    Simulation *simulation = create_test_simulation();

    assert(simulation != NULL);

    int result = simulation_set_parameters(
        simulation, 600e-9, 0.0003, 2.0, 2.0
    );

    assert(result == 1);

    assert(almost_equal(simulation->wavelength, 600e-9));
    assert(almost_equal(simulation->slit_distance, 0.0003));
    assert(almost_equal(simulation->screen_distance, 2.0));
    assert(almost_equal(simulation->amplitude, 2.0));

    simulation_destroy(simulation);
}

void test_simulation_set_parameters_invalid(void) {
    Simulation *simulation = create_test_simulation();

    assert(simulation != NULL);

    assert(simulation_set_parameters(
        simulation, -1.0, 0.0002, 1.0, 1.0
    ) == 0);

    assert(simulation_set_parameters(
        simulation, 500e-9, 0.0, 1.0, 1.0
    ) == 0);

    assert(simulation_set_parameters(
        simulation, 500e-9, 0.0002, 0.0, 1.0
    ) == 0);

    assert(simulation_set_parameters(
        simulation, 500e-9, 0.0002, 1.0, NAN
    ) == 0);

    assert(almost_equal(simulation->wavelength, 500e-9));

    assert(simulation_set_parameters(
        NULL, 500e-9, 0.0002, 1.0, 1.0
    ) == 0);

    simulation_destroy(simulation);
}

void test_simulation_calculate(void) {
    Simulation *simulation = create_test_simulation();

    assert(simulation != NULL);
    assert(simulation_calculate(simulation) == 1);

    for (int y = 0; y < simulation->height; y++) {
        for (int x = 0; x < simulation->width; x++) {
            double value = simulation_get_intensity(
                simulation, x, y
            );

            assert(isfinite(value));
            assert(value >= 0.0);
            assert(value <= 4.0 + EPSILON);
        }
    }

    simulation_destroy(simulation);
}

void test_simulation_symmetry(void) {
    Simulation *simulation = create_test_simulation();

    assert(simulation != NULL);
    assert(simulation_calculate(simulation) == 1);

    for (int y = 0; y < simulation->height; y++) {
        int opposite_y = simulation->height - 1 - y;

        double a = simulation_get_intensity(
            simulation, 0, y
        );

        double b = simulation_get_intensity(
            simulation, 0, opposite_y
        );

        assert(almost_equal(a, b));
    }

    simulation_destroy(simulation);
}

void test_simulation_uniform_rows(void) {
    Simulation *simulation = create_test_simulation();

    assert(simulation != NULL);
    assert(simulation_calculate(simulation) == 1);

    for (int y = 0; y < simulation->height; y++) {
        double expected = simulation_get_intensity(
            simulation, 0, y
        );

        for (int x = 1; x < simulation->width; x++) {
            assert(almost_equal(
                simulation_get_intensity(simulation, x, y),
                expected
            ));
        }
    }

    simulation_destroy(simulation);
}

void test_simulation_get_intensity_invalid(void) {
    Simulation *simulation = create_test_simulation();

    assert(simulation != NULL);

    assert(isnan(simulation_get_intensity(
        simulation, -1, 0
    )));

    assert(isnan(simulation_get_intensity(
        simulation, 100, 0
    )));

    assert(isnan(simulation_get_intensity(
        simulation, 0, -1
    )));

    assert(isnan(simulation_get_intensity(
        simulation, 0, 80
    )));

    assert(isnan(simulation_get_intensity(
        NULL, 0, 0
    )));

    simulation_destroy(simulation);
}

void test_simulation_normalize(void) {
    Simulation *simulation = create_test_simulation();

    assert(simulation != NULL);
    assert(simulation_calculate(simulation) == 1);
    assert(simulation_normalize(simulation) == 1);

    double maximum = 0.0;

    for (int y = 0; y < simulation->height; y++) {
        for (int x = 0; x < simulation->width; x++) {
            double value = simulation_get_intensity(
                simulation, x, y
            );

            assert(value >= 0.0);
            assert(value <= 1.0 + EPSILON);

            if (value > maximum) {
                maximum = value;
            }
        }
    }

    assert(almost_equal(maximum, 1.0));

    simulation_destroy(simulation);
}

void test_simulation_normalize_zero(void) {
    Simulation *simulation = create_test_simulation();

    assert(simulation != NULL);

    assert(simulation_normalize(simulation) == 1);

    for (int y = 0; y < simulation->height; y++) {
        for (int x = 0; x < simulation->width; x++) {
            assert(almost_equal(
                simulation_get_intensity(simulation, x, y),
                0.0
            ));
        }
    }

    simulation_destroy(simulation);
}

void test_simulation_null(void) {
    assert(simulation_calculate(NULL) == 0);
    assert(simulation_normalize(NULL) == 0);

    simulation_destroy(NULL);
}


void test_simulation_extra_coverage(void) {
    Simulation *s = simulation_create(
        10, 10, 0.02, 0.015,
        500e-9, 0.0002, 1.0, 1.0
    );

    assert(s != NULL);

    // Invalid simulation parameters
    double original = s->wavelength;
    s->wavelength = NAN;
    assert(simulation_calculate(s) == 0);
    s->wavelength = original;

    int original_width = s->width;
    s->width = 0;
    assert(simulation_calculate(s) == 0);
    s->width = original_width;

    int original_height = s->height;
    s->height = 0;
    assert(simulation_calculate(s) == 0);
    s->height = original_height;

    double original_screen_width = s->screen_width;
    s->screen_width = NAN;
    assert(simulation_calculate(s) == 0);
    s->screen_width = original_screen_width;

    s->screen_width = 0.0;
    assert(simulation_calculate(s) == 0);
    s->screen_width = original_screen_width;

    double original_screen_height = s->screen_height;
    s->screen_height = NAN;
    assert(simulation_calculate(s) == 0);
    s->screen_height = original_screen_height;

    s->screen_height = 0.0;
    assert(simulation_calculate(s) == 0);
    s->screen_height = original_screen_height;

    // Null intensity buffer
    double *original_buffer = s->intensity;
    s->intensity = NULL;

    assert(simulation_calculate(s) == 0);
    assert(isnan(simulation_get_intensity(s, 0, 0)));
    assert(simulation_normalize(s) == 0);

    s->intensity = original_buffer;

    // Invalid normalization values
    s->intensity[0] = NAN;
    assert(simulation_normalize(s) == 0);

    s->intensity[0] = -1.0;
    assert(simulation_normalize(s) == 0);

    // Invalid dimensions for normalization
    s->intensity[0] = 1.0;

    s->width = 0;
    assert(simulation_normalize(s) == 0);
    s->width = original_width;

    s->height = 0;
    assert(simulation_normalize(s) == 0);
    s->height = original_height;

    simulation_destroy(s);

    // Invalid dimensions during creation
    assert(simulation_create(
        10, 10, NAN, 0.015,
        500e-9, 0.0002, 1.0, 1.0
    ) == NULL);

    assert(simulation_create(
        10, 10, 0.02, NAN,
        500e-9, 0.0002, 1.0, 1.0
    ) == NULL);

    printf("Extra simulation coverage tests passed!\n");
}

void test_simulation_nonfinite_intensity(void) {
    Simulation *s = simulation_create(
        10, 10,
        0.02, 0.015,
        500e-9, 0.0002,
        1.0, 1e308
    );

    assert(s != NULL);

    assert(simulation_calculate(s) == 0);

    simulation_destroy(s);
    printf("Nonfinite intensity test executed!\n");
}


void test_simulation_dimension_overflow(void) {
    // Valid dimensions
    assert(simulation_valid_dimensions(10, 10) == 1);

    // Zero dimensions
    assert(simulation_valid_dimensions(0, 10) == 0);
    assert(simulation_valid_dimensions(10, 0) == 0);

    // Overflow when multiplying width * height
    assert(simulation_valid_dimensions(SIZE_MAX, 2) == 0);

    // The product fits size_t, but the double array does not
    assert(simulation_valid_dimensions(
        SIZE_MAX / sizeof(double) + 1, 1
    ) == 0);

    // Boundary case: largest valid number of doubles
    assert(simulation_valid_dimensions(
        SIZE_MAX / sizeof(double), 1
    ) == 1);

    printf("Simulation dimension overflow tests passed!\n");
}


void run_simulation_tests(void) {
    test_simulation_create();
    test_simulation_create_invalid();
    test_simulation_set_parameters();
    test_simulation_set_parameters_invalid();
    test_simulation_calculate();
    test_simulation_symmetry();
    test_simulation_uniform_rows();
    test_simulation_get_intensity_invalid();
    test_simulation_normalize();
    test_simulation_normalize_zero();
    test_simulation_null();
    test_simulation_extra_coverage();

    printf("All simulation tests passed!\n");
}
