
#include "../services/simulation.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static int fail_malloc = 0;
static int fail_calloc = 0;

void *test_malloc(size_t size) {
    if (fail_malloc) {
        printf("SIMULATED MALLOC FAILURE\n");
        return NULL;
    }
    return malloc(size);
}

void *test_calloc(size_t count, size_t size) {
    if (fail_calloc) {
        printf("SIMULATED CALLOC FAILURE\n");
        return NULL;
    }
    return calloc(count, size);
}

void test_allocation_failures(void) {
    fail_malloc = 1;

    Simulation *s = simulation_create(
        10, 10, 0.02, 0.015,
        500e-9, 0.0002, 1.0, 1.0
    );

    assert(s == NULL);

    fail_malloc = 0;
    fail_calloc = 1;

    s = simulation_create(
        10, 10, 0.02, 0.015,
        500e-9, 0.0002, 1.0, 1.0
    );

    assert(s == NULL);

    fail_calloc = 0;

    printf("Allocation failure tests passed!\n");
}
