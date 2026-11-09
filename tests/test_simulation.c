
#include "../services/simulation.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>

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

    printf("All simulation tests passed!\n");
}
