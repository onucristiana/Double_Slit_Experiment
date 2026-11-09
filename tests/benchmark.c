
#define _POSIX_C_SOURCE 200809L

#include "../services/simulation.h"
#include "../gpu/metal_simulation.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RUNS 10

static double current_time_ms(void) {
    struct timespec time;

    clock_gettime(CLOCK_MONOTONIC, &time);

    return time.tv_sec * 1000.0 +
           time.tv_nsec / 1000000.0;
}

static double benchmark_cpu(Simulation *simulation) {
    double total_time = 0.0;

    for (int i = 0; i < RUNS; i++) {
        double start = current_time_ms();

        if (!simulation_calculate(simulation)) {
            return -1.0;
        }

        double end = current_time_ms();

        total_time += end - start;
    }

    return total_time / RUNS;
}

static double benchmark_gpu(Simulation *simulation) {
    double total_time = 0.0;

    for (int i = 0; i < RUNS; i++) {
        double start = current_time_ms();

        if (!metal_simulation_calculate(simulation)) {
            return -1.0;
        }

        double end = current_time_ms();

        total_time += end - start;
    }

    return total_time / RUNS;
}

static void run_benchmark(int width, int height) {
    Simulation *simulation = simulation_create(
        width,
        height,
        0.02,
        0.015,
        500e-9,
        0.0002,
        1.0,
        1.0
    );

    if (simulation == NULL) {
        printf("Failed to create simulation.\n");
        return;
    }

    /*
     * Warm-up before measuring.
     */
    if (!simulation_calculate(simulation) ||
        !metal_simulation_calculate(simulation)) {
        printf("Warm-up failed.\n");
        simulation_destroy(simulation);
        return;
    }

    double cpu_time = benchmark_cpu(simulation);
    double gpu_time = benchmark_gpu(simulation);

    printf("\nResolution: %d x %d\n", width, height);

    if (cpu_time < 0.0 || gpu_time <= 0.0) {
        printf("Benchmark failed.\n");
        simulation_destroy(simulation);
        return;
    }

    double speedup = cpu_time / gpu_time;

    printf("CPU average: %.4f ms\n", cpu_time);
    printf("GPU average: %.4f ms\n", gpu_time);
    printf("Speedup: %.2fx\n", speedup);

    if (speedup > 1.0) {
        printf("GPU is faster.\n");
    } else {
        printf("CPU is faster.\n");
    }

    simulation_destroy(simulation);
}

int main(void) {
    printf("DOUBLE SLIT EXPERIMENT - BENCHMARK\n");
    printf("Iterations per test: %d\n", RUNS);

    if (!metal_simulation_init()) {
        printf("Metal initialization failed.\n");
        return 1;
    }

    run_benchmark(800, 600);
    run_benchmark(1920, 1080);
    run_benchmark(3840, 2160);

    metal_simulation_destroy();

    return 0;
}
